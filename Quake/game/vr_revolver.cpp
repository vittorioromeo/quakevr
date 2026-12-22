// vr_revolver.cpp -- the game code of QuakeC's vr_revolver.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	// precache_model("progs/v_revolver.mdl");
	bi::precache_model (qstr::progs_v_revolver_mdl);
	// precache_sound("weapons/shotgn2.wav");
	bi::precache_sound (qstr::weapons_shotgn2_wav);
	// precache_sound("weapons/guncock.wav");
	bi::precache_sound (qstr::weapons_guncock_wav);
	// precache_sound("vr/derived/revolver_shot.wav"); // (its shot: layered from the game's own as it loads, vr_audio.cpp)
	bi::precache_sound (qstr::vr_derived_revolver_shot_wav);
	// precache_sound("gunclick.wav");
	bi::precache_sound (qstr::gunclick_wav);
	// precache_sound("vr/reload_ssg_open.wav");
	bi::precache_sound (qstr::vr_reload_ssg_open_wav);
	// precache_sound("vr/reload_ssg_close.wav");
	bi::precache_sound (qstr::vr_reload_ssg_close_wav);
	// precache_sound("vr/reload_ssg_eject.wav");
	bi::precache_sound (qstr::vr_reload_ssg_eject_wav);
	// precache_sound("vr/gadget_click_on.wav");
	bi::precache_sound (qstr::vr_gadget_click_on_wav);
	// };
}

// vr_revolver.qc:129
float VR_Revolver_Chambers ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Chambers);
	// float() VR_Revolver_Chambers = { return RV_CHAMBERS; };
	return G->QVR_HS_RIGHT_HIP_HOLSTER_;
}

// vr_revolver.qc:134
float VR_Revolver_CycleStep (float xWeapon, float xDir)
{
	const FnFrame frame (fnum::VR_Revolver_CycleStep);
	// if(xDir > 0)
	if (xDir > 0.0f)
	{
		// if(xWeapon == WID_SHOTGUN)  { return WID_REVOLVER; }
		if (xWeapon == 4.0f)
		{
			return 31.0f;
		}
		// if(xWeapon == WID_REVOLVER) { return WID_SUPER_SHOTGUN; }
		if (!(xWeapon == 31.0f))
		{
			return qc::VR_NailPistol_CycleStep (xWeapon, xDir);
		}
		return 5.0f;
	}
	// if(xWeapon == WID_SUPER_SHOTGUN) { return WID_REVOLVER; }
	if (xWeapon == 5.0f)
	{
		return 31.0f;
	}
	// if(xWeapon == WID_REVOLVER)      { return WID_SHOTGUN; }
	if (xWeapon == 31.0f)
	{
		return 4.0f;
	}
	// return VR_NailPistol_CycleStep(xWeapon, xDir);
	return qc::VR_NailPistol_CycleStep (xWeapon, xDir);
}

// vr_revolver.qc:151
float VR_RV_Wrap (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RV_Wrap);
	// float(float i) VR_RV_Wrap = { return i - floor(i / RV_CHAMBERS) * RV_CHAMBERS; };
	return i - (qbi::floor (i / G->QVR_HS_RIGHT_HIP_HOLSTER_) * G->QVR_HS_RIGHT_HIP_HOLSTER_);
}

// vr_revolver.qc:154
float VR_RV_Pow4 (float i)
{
	const FnFrame frame (fnum::VR_RV_Pow4);
	// if(i <= 0) { return 1; }
	if (i <= 0.0f)
	{
		return 1.0f;
	}
	// if(i == 1) { return 4; }
	if (i == 1.0f)
	{
		return 4.0f;
	}
	// if(i == 2) { return 16; }
	if (i == 2.0f)
	{
		return 16.0f;
	}
	// if(i == 3) { return 64; }
	if (i == 3.0f)
	{
		return 64.0f;
	}
	// if(i == 4) { return 256; }
	if (i == 4.0f)
	{
		return 256.0f;
	}
	// return 1024;
	return 1024.0f;
}

// vr_revolver.qc:165
float VR_Revolver_Chamber (Ent r, float i)
{
	const FnFrame frame (fnum::VR_Revolver_Chamber);
	float d, t0;
	// float d = floor(r.wi_rv / VR_RV_Pow4(VR_RV_Wrap(i)));
	t0 = E (r)->wi_rv;
	d = qbi::floor (t0 / qc::VR_RV_Pow4 (qc::VR_RV_Wrap (i)));
	// return d - floor(d / 4) * 4;
	t0 = qbi::floor (d / 4.0f) * 4.0f;
	return d - t0;
}

// vr_revolver.qc:171
void VR_Revolver_SetChamber (Ent r, float i, float xState)
{
	const FnFrame frame (fnum::VR_Revolver_SetChamber);
	float t0, t1;
	// i = VR_RV_Wrap(i);
	i = qc::VR_RV_Wrap (i);
	// r.wi_rv = r.wi_rv + (xState - VR_Revolver_Chamber(r, i)) * VR_RV_Pow4(i);
	t0 = E (r)->wi_rv;
	t1 = xState - qc::VR_Revolver_Chamber (r, i);
	t1 = t1 * qc::VR_RV_Pow4 (i);
	t0 = t0 + t1;
	r.set (&qfields::wi_rv, t0);
	// };
}

// vr_revolver.qc:178
float VR_Revolver_Count (Ent r, float xState)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Count);
	float n, i;
	bool t0;
	// float n = 0;
	n = 0.0f;
	// for(float i = 0; i < RV_CHAMBERS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->QVR_HS_RIGHT_HIP_HOLSTER_))
			break;
		// if(VR_Revolver_Chamber(r, i) == xState) { n++; }
		t0 = qc::VR_Revolver_Chamber (r, i) == xState;
		if (t0)
		{
			n = n + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_revolver.qc:189
Str VR_Revolver_Desc (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Desc);
	float k, c;
	int s, ternary, ternary_77504;
	// string s = "";
	s = qstr::empty.id ();
	// for(float k = 0; k < RV_CHAMBERS; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < G->QVR_HS_RIGHT_HIP_HOLSTER_))
			break;
		// float c = VR_Revolver_Chamber(r, r.wi_rv_at + k);
		c = qc::VR_Revolver_Chamber (r, E (r)->wi_rv_at + k);
		// s = strcat(s, c == 1 ? "L" : (c == 2 ? "S" : "-"));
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
		// }
		k = k + 1.0f;
	}
	// return s;
	return Str (s);
}

// vr_revolver.qc:203
void VR_Revolver_Sync (Ent r, float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Sync);
	float live, k, i, pass, t0;
	// xLive = max(0, min(RV_CHAMBERS, xLive));
	xLive = qbi::max_ (0.0f, qbi::min_ (G->QVR_HS_RIGHT_HIP_HOLSTER_, xLive));
	// float live = VR_Revolver_Count(r, 1);
	live = qc::VR_Revolver_Count (r, 1.0f);
	// for(float pass = 0; pass < 2 && live < xLive; pass++)
	pass = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!((pass < 2.0f) && (live < xLive)))
			break;
		// for(k = 1; k <= RV_CHAMBERS && live < xLive; k++)
		k = 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!((k <= G->QVR_HS_RIGHT_HIP_HOLSTER_) && (live < xLive)))
				break;
			// i = VR_RV_Wrap(r.wi_rv_at + k);
			i = qc::VR_RV_Wrap (E (r)->wi_rv_at + k);
			// if(VR_Revolver_Chamber(r, i) == pass * 2)
			if (qc::VR_Revolver_Chamber (r, i) == (pass * 2.0f))
			{
				// VR_Revolver_SetChamber(r, i, 1);
				qc::VR_Revolver_SetChamber (r, i, 1.0f);
				// live++;
				live = live + 1.0f;
			}
			// }
			k = k + 1.0f;
		}
		// }
		pass = pass + 1.0f;
	}
	// for(k = RV_CHAMBERS; k >= 1 && live > xLive; k--)
	k = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	for (;;)
	{
		frame.loop ();
		if (!((k >= 1.0f) && (live > xLive)))
			break;
		// i = VR_RV_Wrap(r.wi_rv_at + k);
		i = qc::VR_RV_Wrap (E (r)->wi_rv_at + k);
		// if(VR_Revolver_Chamber(r, i) == 1)
		t0 = qc::VR_Revolver_Chamber (r, i) == 1.0f;
		if (QI (t0))
		{
			// VR_Revolver_SetChamber(r, i, 0);
			qc::VR_Revolver_SetChamber (r, i, 0.0f);
			// live--;
			live = live + -1.0f;
		}
		// }
		k = k + -1.0f;
	}
	// };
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
	// r.wi_rv_at = VR_RV_Wrap(r.wi_rv_at + 1);
	r.set (&qfields::wi_rv_at, qc::VR_RV_Wrap (E (r)->wi_rv_at + 1.0f));
	// r.wi_rv_ofs = 0; (closed, a line-up turn still under way goes on from where it is: VR_Revolver_LineUp)
	if (E (r)->wi_rv_open != 0.0f)
	{
		r.set (&qfields::wi_rv_ofs, 0.0f);
	}
	// r.wi_rv_spin = 0;
	r.set (&qfields::wi_rv_spin, 0.0f);
	// };
}

// vr_revolver.qc:244
Ent VR_Revolver_Hand (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Hand);
	int h, ternary;
	// entity h = xHand == cVR_OffHand ? p.vr_rv_h2 : p.vr_rv_h;
	if (xHand == G->cVR_OffHand)
	{
		ternary = E (p)->vr_rv_h2.ofs ();
	}
	else
	{
		ternary = E (p)->vr_rv_h.ofs ();
	}
	h = ternary;
	// if(!h)
	if (!h)
	{
		// h = spawn();
		h = bi::spawn ().ofs ();
		// h.classname = "rv_hand";
		Ent (h).set (&qfields::classname, qstr::rv_hand);
		// h.owner = p;
		Ent (h).set (&qfields::owner, p);
		// if(xHand == cVR_OffHand) { p.vr_rv_h2 = h; } else { p.vr_rv_h = h; }
		if (xHand == G->cVR_OffHand)
		{
			p.set (&qfields::vr_rv_h2, Ent (h));
			// return h;
			return Ent (h);
		}
		// if(xHand == cVR_OffHand) { p.vr_rv_h2 = h; } else { p.vr_rv_h = h; }
		p.set (&qfields::vr_rv_h, Ent (h));
	}
	// return h;
	return Ent (h);
}

// vr_revolver.qc:257
float VR_RV_AngleNorm (float a)
{
	const FnFrame frame (fnum::VR_RV_AngleNorm);
	float ternary, t0;
	// a = a - floor(a / 360) * 360;
	t0 = qbi::floor (a / 360.0f) * 360.0f;
	a = a - t0;
	// return a > 180 ? a - 360 : a;
	if (a > 180.0f)
	{
		ternary = a - 360.0f;
		return ternary;
	}
	ternary = a;
	return ternary;
}

// vr_revolver.qc:267
float VR_Revolver_Frame (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Frame);
	float t3 = F (83046); // (read before written on a path: the VM's slot)
	float t1;
	glm::vec3 ternary, ax, ternary_77506, ternary_77509;
	// vr_rv_port = VR_HAND_FIELD(self, xHand, loadportpos, offloadportpos);
	if (xHand == G->TRUE_)
	{
		ternary = self->loadportpos;
	}
	else
	{
		ternary = self->offloadportpos;
	}
	G->vr_rv_port = ternary;
	// vector ax = VR_HAND_FIELD(self, xHand, loadportaxis, offloadportaxis);
	if (xHand == G->TRUE_)
	{
		ternary_77506 = self->loadportaxis;
	}
	else
	{
		ternary_77506 = self->offloadportaxis;
	}
	ax = ternary_77506;
	// makevectors(VRGetEntHandRot(self, xHand));
	bi::makevectors (
	    (self->handrot * float (xHand != G->cVR_OffHand)) + (self->offhandrot * float (xHand == G->cVR_OffHand)));
	// vr_rv_axis = ax == '0 0 0' ? v_forward : normalize(ax);
	if (qveq (ax, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary_77509 = G->v_forward;
	}
	else
	{
		ternary_77509 = qbi::normalize (ax);
	}
	G->vr_rv_axis = ternary_77509;
	// vr_rv_up = normalize(v_up - vr_rv_axis * (v_up * vr_rv_axis));
	G->vr_rv_up = qbi::normalize (G->v_up - (G->vr_rv_axis * qdot (G->v_up, G->vr_rv_axis)));
	// vr_rv_left = VR_Cross(vr_rv_up, vr_rv_axis);
	G->vr_rv_left = qc::VR_Cross (G->vr_rv_up, G->vr_rv_axis);
	// if(xHand == cVR_OffHand) (propguns: a gun not in a hand worked on it is not mirrored: reloadFreeRevolverFrame)
	if (xHand == G->cVR_OffHand && !qc::reloadFreeGunOnNow ())
	{
		// vr_rv_left = -vr_rv_left; // (the model's +y: the gun mirrored in the off hand)
		G->vr_rv_left = glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_rv_left;
	}
	// return ax != '0 0 0' && vlen(vr_rv_port - VRGetEntHandPos(self, xHand)) < 64;
	t1 = qvne (ax, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (QI (t1))
	{
		t3 = qbi::vlen (G->vr_rv_port - ((self->handpos * float (xHand != G->cVR_OffHand)) +
		                                 (self->offhandpos * float (xHand == G->cVR_OffHand)))) < 64.0f;
	}
	return t1 && t3;
}

// vr_revolver.qc:284
float VR_Revolver_ChamberFor (Ent self, float xGunHand, Ent r, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_ChamberFor);
	float best, bestOff, i, a, turn, ternary, off, t0, t1;
	glm::vec3 d;
	// float best = -1;
	best = -1.0f;
	// float bestOff = 1000;
	bestOff = 1000.0f;
	// vector d = '0 0 0';
	d = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(VR_Revolver_Frame(xGunHand))
	t0 = qc::VR_Revolver_Frame (self, xGunHand) != 0.0f;
	if (QI (t0))
	{
		// d = xAt - vr_rv_port;
		d = xAt - G->vr_rv_port;
		// d = d - vr_rv_axis * (d * vr_rv_axis);
		d = d - (G->vr_rv_axis * qdot (d, G->vr_rv_axis));
	}
	// if(vlen(d) < 0.1)
	t0 = qbi::vlen (d) < 0.100000001f;
	if (QI (t0))
	{
		// for(i = 1; i <= RV_CHAMBERS; i++)
		i = 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i <= G->QVR_HS_RIGHT_HIP_HOLSTER_))
				break;
			// if(VR_Revolver_Chamber(r, r.wi_rv_at + i) == 0)
			t0 = qc::VR_Revolver_Chamber (r, E (r)->wi_rv_at + i) == 0.0f;
			if (QI (t0))
			{
				// return VR_RV_Wrap(r.wi_rv_at + i);
				return qc::VR_RV_Wrap (E (r)->wi_rv_at + i);
			}
			// }
			i = i + 1.0f;
		}
		// return -1;
		return -1.0f;
	}
	// float a = atan2(d * vr_rv_up, d * vr_rv_left) * 57.29578;
	a = bi::atan2 (qdot (d, G->vr_rv_up), qdot (d, G->vr_rv_left)) * 57.2957802f;
	// float turn = VR_Revolver_CylAngle(r) + (r.wi_rv_open ? RV_SWING : 0);
	t1 = qc::VR_Revolver_CylAngle (r);
	if (E (r)->wi_rv_open != 0.0f)
	{
		ternary = G->RV_SWING_;
	}
	else
	{
		ternary = 0.0f;
	}
	turn = t1 + ternary;
	// for(i = 0; i < RV_CHAMBERS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->QVR_HS_RIGHT_HIP_HOLSTER_))
			break;
		// if(VR_Revolver_Chamber(r, i) != 0)
		t0 = qc::VR_Revolver_Chamber (r, i) != 0.0f;
		if (QI (t0))
		{
			// continue;
			// float off = fabs(VR_RV_AngleNorm(90 + 60 * i + turn - a));
		}
		else
		{
			off = qbi::fabs (qc::VR_RV_AngleNorm (((90.0f + (60.0f * i)) + turn) - a));
			// if(off < bestOff)
			if (off < bestOff)
			{
				// bestOff = off;
				bestOff = off;
				// best = i;
				best = i;
			}
			// }
		}
		i = i + 1.0f;
	}
	// return best;
	return best;
}

// vr_revolver.qc:328
void VR_RV_Sound (Ent p, float xChannel, Str xSample, float xVolume, float xPitch)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RV_Sound);
	float v, t0, t1;
	// float v = xVolume * cvar_hget(cvarh_vr_reload_volume);
	v = xVolume * qbi::cvar_hget (G->cvarh_vr_reload_volume);
	// if(v > 0)
	if (v > 0.0f)
	{
		// sound_pitch(p, xChannel, xSample, min(1, v), ATTN_NORM, xPitch + crandom() * 2);
		t0 = qbi::min_ (1.0f, v);
		t1 = qc::crandom () * 2.0f;
		qc::sound_pitch (p, xChannel, xSample, t0, G->TRUE_, xPitch + t1);
	}
	// };
}

// vr_revolver.qc:340
void VR_Revolver_SlugBegin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_SlugBegin);
	float base, t0;
	// float base = VR_WpnDmg(self, cvarh_vr_dmg_revolver, 15);
	base = qc::VR_WpnDmg (self, G->cvarh_vr_dmg_revolver, 15.0f);
	// vr_pellet_damage = base * (1 + random() * max(0, min(1, cvar_hget(cvarh_vr_revolver_dmg_random))));
	t0 = qbi::random ();
	t0 = t0 * qbi::max_ (0.0f, qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_revolver_dmg_random)));
	G->vr_pellet_damage = base * (1.0f + t0);
	// if(self.flags & FL_CLIENT)
	if ((float)((int)self->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// vr_pellet_heavy_mult = max(0, cvar_hget(cvarh_vr_revolver_heavy_mult));
		G->vr_pellet_heavy_mult = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_heavy_mult));
		// vr_pellet_heavy_health = cvar_hget(cvarh_vr_revolver_heavy_health);
		G->vr_pellet_heavy_health = qbi::cvar_hget (G->cvarh_vr_revolver_heavy_health);
		// vr_decap_weapon = QVR_DECAP_REVOLVER; // (head pops: vr_decap.qc)
		G->vr_decap_weapon = G->IID_EMPATHY_SHIELDS_;
	}
	// vr_pellet_last = 0;
	G->vr_pellet_last = 0.0f;
	// vr_pellet_last_ent = world;
	G->vr_pellet_last_ent = G->world;
	// };
}

// vr_revolver.qc:354
void VR_Revolver_SlugEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_SlugEnd);
	// vr_decap_weapon = 0;
	G->vr_decap_weapon = 0.0f;
	// vr_pellet_damage = 0;
	G->vr_pellet_damage = 0.0f;
	// vr_pellet_heavy_mult = 0;
	G->vr_pellet_heavy_mult = 0.0f;
	// vr_pellet_heavy_health = 0;
	G->vr_pellet_heavy_health = 0.0f;
	// };
}

// vr_revolver.qc:364
void VR_Revolver_SlugFrom (glm::vec3 xFrom, glm::vec3 xDir, float xRange)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_SlugFrom);
	// VR_DamageCredit_FromHand(self, self, cVR_MainHand);
	qc::VR_DamageCredit_FromHand (G->self, G->self, G->TRUE_);
	// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', xDir);
	qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), xDir);
	// vr_tracer_hand = cVR_MainHand;
	G->vr_tracer_hand = G->TRUE_;
	// vr_tracer_from = xFrom;
	G->vr_tracer_from = xFrom;
	// VR_Revolver_SlugBegin();
	qc::VR_Revolver_SlugBegin (game::self ());
	// FireBulletsImpl(1, xDir, '0 0 0', xFrom, xRange, FALSE);
	qc::FireBulletsImpl (1.0f, xDir, glm::vec3 (0.0f, 0.0f, 0.0f), xFrom, xRange, G->cVR_OffHand);
	// vr_rv_lastdmg = vr_pellet_last;
	G->vr_rv_lastdmg = G->vr_pellet_last;
	// vr_rv_lastpart = vr_pellet_last_part;
	G->vr_rv_lastpart = G->vr_pellet_last_part;
	// vr_rv_lasthit = vr_pellet_last_ent;
	G->vr_rv_lasthit = G->vr_pellet_last_ent;
	// VR_Revolver_SlugEnd();
	qc::VR_Revolver_SlugEnd ();
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// };
}

// vr_revolver.qc:381
void W_FireRevolver (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireRevolver);
	float client, vol, k, t0, t2, t3, t5;
	int rec, h, ternary, ternary_77506, t4;
	glm::vec3 v6;
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip (game::self (), xHand) < 1.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// float client = (self.flags & FL_CLIENT) != 0;
	client = (float)((int)E (G->self)->flags & (int)G->FL_CLIENT_) != 0.0f;
	// vr_rv_bot_slugs = vr_rv_bot_slugs + (client && !self.ishuman);
	t0 = client != 0.0f;
	if (QI (t0))
	{
		t0 = !E (G->self)->ishuman;
	}
	G->vr_rv_bot_slugs = G->vr_rv_bot_slugs + (client && t0);
	// float vol = max(0, min(4, cvar_hget(cvarh_vr_revolver_volume)));
	vol = qbi::max_ (0.0f, qbi::min_ (4.0f, qbi::cvar_hget (G->cvarh_vr_revolver_volume)));
	// sound_pitch(self, VRGetGunChannel(xHand), "vr/derived/revolver_shot.wav", vol, ATTN_NORM, 100 + crandom() * 3);
	t3 = (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand));
	t2 = qc::crandom () * 3.0f;
	qc::sound_pitch (G->self, t3, qstr::vr_derived_revolver_shot_wav, vol, G->TRUE_, 100.0f + t2);
	// delAmmoOrClipAndUpdateCounter(xHand, AID_SHELLS, 1);
	qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, G->TRUE_, 1.0f);
	// entity rec = VRGetEntWeaponInst(self, xHand);
	rec = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	// if(client && rec)
	if (client && QF (rec))
	{
		// VR_Revolver_SetChamber(rec, rec.wi_rv_at, 2);
		qc::VR_Revolver_SetChamber (Ent (rec), E (rec)->wi_rv_at, 2.0f);
	}
	// VR_Revolver_SlugBegin();
	qc::VR_Revolver_SlugBegin (game::self ());
	// float k = max(0, cvar_hget(cvarh_vr_revolver_spread)) * 0.0174533; // (radians: small, its tangent)
	k = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_spread)) * 0.0174532998f;
	// FireBullets(xHand, 1, VRGetWeaponFireRotFwd(xHand), '1 1 0' * k);
	qc::FireBullets (xHand, 1.0f, qc::VRGetWeaponFireRotFwd (game::self (), xHand), glm::vec3 (1.0f, 1.0f, 0.0f) * k);
	// VR_Revolver_SlugEnd();
	qc::VR_Revolver_SlugEnd ();
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.punchangle_x = -4;
	QSETF (G->self, fld::punchangle_x, 244236, -4.0f);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp; slot 38's Recoil, Flash)
	qc::VR_WeaponFired (game::self (), xHand);
	// VRGunHaptic(xHand, 0.16, 50, 1);
	qc::VRGunHaptic (game::self (), xHand, 0.159999996f, 50.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 2);
	bi::particle2 ((E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                   (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               G->QVR_HS_RIGHT_HIP_HOLSTER_,
	               2.0f);
	// if(client)
	if (client != 0.0f)
	{
		// entity h = VR_Revolver_Hand(self, xHand);
		h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
		// h.rvh_smoke = time + 0.25;
		Ent (h).set (&qfields::rvh_smoke, G->time + 0.25f);
		// vr_rv_shots++;
		G->vr_rv_shots = G->vr_rv_shots + 1.0f;
		// vr_rv_lastdmg = vr_pellet_last;
		G->vr_rv_lastdmg = G->vr_pellet_last;
		// vr_rv_lastpart = vr_pellet_last_part;
		G->vr_rv_lastpart = G->vr_pellet_last_part;
		// vr_rv_lasthit = vr_pellet_last_ent;
		G->vr_rv_lasthit = G->vr_pellet_last_ent;
	}
	// if(cvar_hget(cvarh_vr_debug_shots))
	t3 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t3))
	{
		// VRGetMuzzlePos(xHand), getCurrentAmmoOrClip(xHand), rec ? VR_Revolver_Desc(rec) : "?", vr_pellet_last,
		v6 = (E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
		     (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand));
		t4 = QI (qc::getCurrentAmmoOrClip (game::self (), xHand));
		if (rec)
		{
			t5 = qc::VR_Revolver_Desc (Ent (rec)).bits ();
			ternary = QI (t5);
		}
		else
		{
			ternary = qstr::qmark.id ();
			// vr_pellet_last_ent ? vr_pellet_last_ent.classname : "nothing", vr_pellet_last_part));
		}
		if (G->vr_pellet_last_ent)
		{
			ternary_77506 = E (G->vr_pellet_last_ent)->classname.id ();
		}
		else
		{
			ternary_77506 = qstr::nothing.id ();
		}
		bi::dprint (
		    bi::sprintf (qstr::revolver_hand_g_fired_from_v, xHand, v6, t4, ternary, G->vr_pellet_last, ternary_77506, G->vr_pellet_last_part));
	}
	// };
}

// vr_revolver.qc:429
void VR_Revolver_Fall (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Fall);
	float t1 = F (77505); // (read before written on a path: the VM's slot)
	float ternary, t3;
	int h, rec, ternary_77503, t0;
	// entity h = VR_Revolver_Hand(self, xHand);
	h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
	// entity rec = VRGetEntWeaponInst(self, xHand);
	rec = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	// h.rvh_fire_at = 0;
	Ent (h).set (&qfields::rvh_fire_at, 0.0f);
	// h.rvh_shot_at = time;
	t0 = QCPP_ADDRESS (h, fld::rvh_shot_at, 244316);
	QCPP_STOREP (t0, QI (G->time));
	// if(rec && VR_Revolver_Chamber(rec, rec.wi_rv_at) == 1 && getCurrentAmmoOrClip(xHand) >= 1)
	if (rec)
	{
		t0 = QI (qc::VR_Revolver_Chamber (Ent (rec), E (rec)->wi_rv_at) == 1.0f);
	}
	t0 = QI (QF (rec) && QF (t0));
	if (t0)
	{
		t1 = qc::getCurrentAmmoOrClip (game::self (), xHand) >= 1.0f;
	}
	if (QF (t0) && t1)
	{
		// self.show_hostile = time + 1;
		game::self ().set (&qfields::show_hostile, G->time + 1.0f);
		// VR_Stealth_Shot(self, WID_REVOLVER); // QVR: heard by its loudness (vr_stealth.qc)
		qc::VR_Stealth_Shot (G->self, 31.0f);
		// RuneApplyBlackNoise(self);
		qc::RuneApplyBlackNoise (G->self);
		// SuperDamageSound();
		qc::SuperDamageSound (game::self ());
		// W_FireRevolver(xHand);
		qc::W_FireRevolver (xHand);
		// return;
		return;
	}
	// sound(self, VRGetHandChannel(xHand), "gunclick.wav", 1, ATTN_NORM);
	qc::sound (G->self,
	           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	           qstr::gunclick_wav,
	           1.0f,
	           G->TRUE_);
	// VRGunHaptic(xHand, 0.03, 180, 0.4);
	qc::VRGunHaptic (game::self (), xHand, 0.0299999993f, 180.0f, 0.400000006f);
	// vr_rv_dry++;
	G->vr_rv_dry = G->vr_rv_dry + 1.0f;
	// if(cvar_hget(cvarh_vr_debug_shots))
	t3 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t3))
	{
		// dprint(sprintf("revolver: click, hand %g (chamber %g: %s)\n", xHand, rec ? rec.wi_rv_at : -1,
		if (rec)
		{
			ternary = E (rec)->wi_rv_at;
		}
		else
		{
			ternary = -1.0f;
			// rec ? VR_Revolver_Desc(rec) : "?"));
		}
		if (rec)
		{
			t3 = qc::VR_Revolver_Desc (Ent (rec)).bits ();
			ternary_77503 = QI (t3);
		}
		else
		{
			ternary_77503 = qstr::qmark.id ();
		}
		bi::dprint (bi::sprintf (qstr::revolver_click_hand_g_chamber_g, xHand, ternary, ternary_77503));
	}
	// };
}

// vr_revolver.qc:458
void VR_Revolver_Attack (float xHand, float, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Attack);
	float cool, cock, t0, t1, t3;
	int h, rec;
	// entity h = VR_Revolver_Hand(self, xHand);
	h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
	// if(h.rvh_rearm && !VR_Haste_FullAuto(self)) // (hasted, full auto: VR_Haste_FullAuto)
	t0 = E (h)->rvh_rearm;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qc::VR_Haste_FullAuto (G->self);
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// h.rvh_rearm = TRUE;
	Ent (h).set (&qfields::rvh_rearm, G->TRUE_);
	// entity rec = VRGetEntWeaponInst(self, xHand);
	rec = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	// if(!rec || h.rvh_fire_at > 0)
	t0 = QCPP_ENOT (rec);
	if (!QI (t0))
	{
		t1 = E (h)->rvh_fire_at > 0.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(rec.wi_rv_open)
	if (E (rec)->wi_rv_open != 0.0f)
	{
		// if(VR_FlatPlay(self))
		t0 = qc::VR_FlatPlay (G->self) != 0.0f;
		if (QI (t0))
		{
			// sound(self, VRGetHandChannel(xHand), "gunclick.wav", 1, ATTN_NORM);
			qc::sound (G->self,
			           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
			           qstr::gunclick_wav,
			           1.0f,
			           G->TRUE_);
			// *xOutAttackFinished = time + 0.5;
			QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.5f));
			// VR_Reload_Log(sprintf("a dry click: the revolver (hand %g) is open", xHand));
			qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::a_dry_click_the_revolver_hand, xHand).bits ()))));
			// return;
			return;
		}
		// VR_Reload_Log("the revolver's cylinder is out: it doesn't fire");
		qc::VR_Reload_Log (qstr::the_revolver_s_cylinder_is_out);
		// return;
		return;
	}
	// float cool = max(0.05, cvar_hget(cvarh_vr_revolver_cooldown));
	cool = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_revolver_cooldown));
	// *xOutAttackFinished = time + RuneApplyHell(cool, self);
	F (OFS_RETURN) = qc::RuneApplyHell (cool, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	// VR_Revolver_Advance(rec);
	qc::VR_Revolver_Advance (Ent (rec));
	// VRSetWeaponFrame(xHand, 1); // (the hammer cocked)
	qc::VRSetWeaponFrame (game::self (), xHand, 1.0f);
	// float cock = max(0, cvar_hget(cvarh_vr_revolver_cock_time));
	cock = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_cock_time));
	// h.rvh_fire_at = time + cock;
	Ent (h).set (&qfields::rvh_fire_at, G->time + cock);
	// if(cvar_hget(cvarh_vr_debug_shots) >= 2)
	t3 = qbi::cvar_hget (G->cvarh_vr_debug_shots) >= 2.0f;
	if (QI (t3))
	{
		// VR_Revolver_Desc(rec)));
		I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (rec)).id ();
		bi::dprint (bi::sprintf (qstr::revolver_the_trigger_hand_g_cocked, xHand, E (rec)->wi_rv_at, F (OFS_RETURN)));
	}
	// if(cock <= 0)
	if (cock <= 0.0f)
	{
		// VR_Revolver_Fall(xHand);
		qc::VR_Revolver_Fall (xHand);
	}
	// };
}

// vr_revolver.qc:506
void VR_Revolver_Open (float xHand, Ent r, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Open);
	int h;
	// entity h = VR_Revolver_Hand(self, xHand);
	h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
	// r.wi_rv_open = 1;
	r.set (&qfields::wi_rv_open, 1.0f);
	// r.wi_rv_spin = 0;
	r.set (&qfields::wi_rv_spin, 0.0f);
	// r.wi_rv_ofs = 0;
	r.set (&qfields::wi_rv_ofs, 0.0f);
	// h.rvh_toggled = time;
	Ent (h).set (&qfields::rvh_toggled, G->time);
	// h.rvh_ejrun = h.rvh_ejpeak = h.rvh_ejframes = 0;
	Ent (h).set (&qfields::rvh_ejframes, 0.0f);
	Ent (h).set (&qfields::rvh_ejpeak, 0.0f);
	Ent (h).set (&qfields::rvh_ejrun, 0.0f);
	// VR_RV_Sound(self, VRGetGunChannel(xHand), "vr/reload_ssg_open.wav", 0.9, 135);
	qc::VR_RV_Sound (G->self,
	                 (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	                 qstr::vr_reload_ssg_open_wav,
	                 0.899999976f,
	                 135.0f);
	// VR_Reload_Haptic(self, xHand, 0.06, 90, 0.8);
	qc::VR_Reload_Haptic (G->self, xHand, 0.0599999987f, 90.0f, 0.800000012f);
	// vr_rv_opened++;
	G->vr_rv_opened = G->vr_rv_opened + 1.0f;
	// vr_rv_lasthow = xHow;
	G->vr_rv_lasthow = xHow;
	// VR_Reload_Log(sprintf("the revolver (hand %g) swung out by %s: %s", xHand, xHow, VR_Revolver_Desc(r)));
	I (OFS_RETURN) = qc::VR_Revolver_Desc (r).id ();
	qc::VR_Reload_Log (
	    Str (Str (QI (bi::sprintf (qstr::the_revolver_hand_g_swung_out, xHand, xHow, F (OFS_RETURN)).bits ()))));
	// };
}

// vr_revolver.qc:522
float VR_Revolver_IsOut (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_IsOut);
	// return r != world && r.wi_rv_open;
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
	// r.wi_rv_open = 0;
	r.set (&qfields::wi_rv_open, 0.0f);
	// r.wi_rv_spin = 0;
	r.set (&qfields::wi_rv_spin, 0.0f);
	// r.wi_rv_ofs = 0; (or the line-up's turn still to draw)
	r.set (&qfields::wi_rv_ofs, turn);
	// };
}

// vr_revolver.qc:536
void VR_Revolver_Close (float xHand, Ent r, Str xHow)
{
	const float turn = VR_Revolver_LineUp (r.ofs ());
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Close);
	float t2;
	int h;
	// entity h = VR_Revolver_Hand(self, xHand);
	h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
	// r.wi_rv_open = 0;
	r.set (&qfields::wi_rv_open, 0.0f);
	// r.wi_rv_spin = 0;
	r.set (&qfields::wi_rv_spin, 0.0f);
	// r.wi_rv_ofs = 0; (or the line-up's turn still to draw)
	r.set (&qfields::wi_rv_ofs, turn);
	// h.rvh_toggled = time;
	Ent (h).set (&qfields::rvh_toggled, G->time);
	// VR_RV_Sound(self, VRGetGunChannel(xHand), "vr/reload_ssg_close.wav", 1, 125);
	qc::VR_RV_Sound (G->self,
	                 (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	                 qstr::vr_reload_ssg_close_wav,
	                 1.0f,
	                 125.0f);
	// VR_Reload_Haptic(self, xHand, 0.08, 60, 1);
	qc::VR_Reload_Haptic (G->self, xHand, 0.0799999982f, 60.0f, 1.0f);
	// vr_rv_closed++;
	G->vr_rv_closed = G->vr_rv_closed + 1.0f;
	// vr_rv_lasthow = xHow;
	G->vr_rv_lasthow = xHow;
	// VR_Reload_Log(sprintf("the revolver (hand %g) swung home by %s: %s, %g live", xHand, xHow, VR_Revolver_Desc(r),
	// VR_Revolver_Count(r, 1)));
	t2 = qc::VR_Revolver_Desc (r).bits ();
	F (OFS_RETURN) = qc::VR_Revolver_Count (r, 1.0f);
	qc::VR_Reload_Log (
	    Str (Str (QI (bi::sprintf (qstr::the_revolver_hand_g_swung_home, xHand, xHow, t2, F (OFS_RETURN)).bits ()))));
	// };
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
	// entity h = VR_Revolver_Hand(self, xHand);
	h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
	// float spent = VR_Revolver_Count(r, 2);
	spent = qc::VR_Revolver_Count (r, 2.0f);
	// float keep = vr_rv_keep_live || (cvar_hget(cvarh_vr_revolver_spent_first) && spent > 0);
	t0 = G->vr_rv_keep_live != 0.0f;
	if (!QI (t0))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_revolver_spent_first);
		t0 = t0 && (spent > 0.0f);
	}
	keep = G->vr_rv_keep_live || t0;
	// float live = keep ? 0 : VR_Revolver_Count(r, 1);
	if (keep != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qc::VR_Revolver_Count (r, 1.0f);
	}
	live = ternary;
	// if(keep)
	if (keep != 0.0f)
	{
		// for(float c = 0; c < RV_CHAMBERS; c++)
		c = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(c < G->QVR_HS_RIGHT_HIP_HOLSTER_))
				goto s244631;
			// if(VR_Revolver_Chamber(r, c) == 2)
			t0 = qc::VR_Revolver_Chamber (r, c) == 2.0f;
			if (QI (t0))
			{
				// VR_Revolver_SetChamber(r, c, 0);
				qc::VR_Revolver_SetChamber (r, c, 0.0f);
			}
			// }
			c = c + 1.0f;
		}
	}
	// r.wi_rv = 0;
	r.set (&qfields::wi_rv, 0.0f);
	// VRSetEntWeaponClip(self, xHand, 0);
	qc::VRSetEntWeaponClip (G->self, xHand, 0.0f);
	// VR_Reload_AmmoChanged(self);
s244631:
	qc::VR_Reload_AmmoChanged (G->self);
	// h.rvh_rod = time + 0.35;
	Ent (h).set (&qfields::rvh_rod, G->time + 0.349999994f);
	// VR_RV_Sound(self, CHAN_AUTO, "vr/reload_ssg_eject.wav", 0.9, 115);
	qc::VR_RV_Sound (G->self, G->cVR_OffHand, qstr::vr_reload_ssg_eject_wav, 0.899999976f, 115.0f);
	// VR_Reload_Haptic(self, xHand, 0.05, 140, 0.6);
	qc::VR_Reload_Haptic (G->self, xHand, 0.0500000007f, 140.0f, 0.600000024f);
	// if(spent > 0) (propguns: the client's casings come out of the gun drawn in that hand: none for a gun not in it)
	if (spent > 0.0f && !qc::reloadFreeGunOnNow ())
	{
		// ejectcasings(xHand, QVR_CASING_SLUG, spent, 0.02, xPush == '0 0 0' ? 0 : QVR_CASING_PUSHED); // (blue, as the chambers' spent slugs)
		if (qveq (xPush, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			ternary_77511 = 0.0f;
		}
		else
		{
			ternary_77511 = G->VR_ATT_DAGGER_;
		}
		bi::ejectcasings (xHand, G->TRUE_, spent, 0.0199999996f, ternary_77511);
	}
	else if (spent > 0.0f)
	{
		// propguns2 (his VR note 2026-12-04 17:17: a revolver prop's ejector "the spent shells do not get ejected. Only
		// unspent shells"): out of that gun's swung-out cylinder where it is, as every client draws it
		const int pushed = qveq (xPush, glm::vec3 (0.0f)) ? 0 : (int)G->VR_ATT_DAGGER_; // (QVR_CASING_PUSHED, as above)
		qvr::server::sendEjectGun (Ent (qc::reloadFreeGunOnNow ()).ed (), 1, (int)spent, pushed, 0.0199999996f);
	}
	// VR_Revolver_Frame(xHand);
	qc::VR_Revolver_Frame (self, xHand);
	// vector at = vr_rv_port;
	at = G->vr_rv_port;
	// if(vlen(at - VRGetEntHandPos(self, xHand)) > 64)
	t1 = qbi::vlen (at - ((self->handpos * float (xHand != G->cVR_OffHand)) +
	                      (self->offhandpos * float (xHand == G->cVR_OffHand)))) > 64.0f;
	if (QI (t1))
	{
		// at = VRGetEntHandPos(self, xHand); // (no load point reported: a bot's, a test's)
		at = (self->handpos * float (xHand != G->cVR_OffHand)) + (self->offhandpos * float (xHand == G->cVR_OffHand));
	}
	// for(float i = 0; i < live; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < live))
			break;
		// float a = (90 + 60 * i) * 0.0174533;
		a = (90.0f + (60.0f * i)) * 0.0174532998f;
		// vector from = at + (vr_rv_left * cos(a) + vr_rv_up * sin(a)) * 0.9 - vr_rv_axis * 1.5;
		v6 = G->vr_rv_left * qbi::cos (a);
		v6 = at + ((v6 + (G->vr_rv_up * qbi::sin (a))) * 0.899999976f);
		from = v6 - (G->vr_rv_axis * 1.5f);
		// entity s = VR_Reload_MakeRound(0, AID_SHELLS, 1, from, vectoangles(vr_rv_axis));
		s = qc::VR_Reload_MakeRound (0.0f, G->TRUE_, 1.0f, from, bi::vectoangles (G->vr_rv_axis)).ofs ();
		// s.skin = 1; // (the blue slug, as in its chambers: vr_shell_live.mdl's skin 1)
		Ent (s).set (&qfields::skin, 1.0f);
		// VR_Reload_MarkFresh(s, self); // (not back in by contact until it has left the cylinder)
		qc::VR_Reload_MarkFresh (Ent (s), G->self);
		// wpnany (his VR note vrtesthall_2026-12-03_01-10-30: "If I eject revolver shells that are not spent towards the
		// ammo pouch and they physically collide with the ammo pouch, they should be ... put back in the pouch"): an
		// unspent round thrown out goes back into his pouch when it meets it (VR_Reload_PouchCatchFrame), as a magazine.
		Ent (s).set (&qfields::vr_ammo_ejected_by, G->self);
		Ent (s).set (&qfields::vr_ammo_ejected_hand, xHand);
		// if(xPush == '0 0 0')
		if (qveq (xPush, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// s.velocity = VRGetEntHandVel(self, xHand) * VRMetersToUnits() - vr_rv_axis * 40 + '0 0 1' * (20 + random() * 20) +
			v10 = (self->handvel * float (xHand != G->cVR_OffHand)) + (self->offhandvel * float (xHand == G->cVR_OffHand));
			v9 = (v10 * qc::VRMetersToUnits ()) + qc::VR_Reload_CarrierVel (G->self.ofs ()); // (+ the motion he carries)
			v9 = v9 - (G->vr_rv_axis * 40.0f);
			t3 = qbi::random () * 20.0f;
			v9 = v9 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (20.0f + t3));
			// (vr_rv_left * crandom() + vr_rv_up * crandom()) * 15;
			F (OFS_RETURN) = qc::crandom ();
			v10 = G->vr_rv_left * F (OFS_RETURN);
			F (OFS_RETURN) = qc::crandom ();
			Ent (s).set (&qfields::velocity, v9 + ((v10 + (G->vr_rv_up * F (OFS_RETURN))) * 15.0f));
			// else
			// s.velocity = xPush * VRMetersToUnits() * max(0, cvar_hget(cvarh_vr_revolver_eject_impulse)) +
		}
		else
		{
			v9 = xPush * qc::VRMetersToUnits ();
			v9 = (v9 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_eject_impulse))) +
			     qc::VR_Reload_CarrierVel (G->self.ofs ());
			// (vr_rv_left * crandom() + vr_rv_up * crandom()) * 4;
			F (OFS_RETURN) = qc::crandom ();
			v10 = G->vr_rv_left * F (OFS_RETURN);
			F (OFS_RETURN) = qc::crandom ();
			Ent (s).set (&qfields::velocity, v9 + ((v10 + (G->vr_rv_up * F (OFS_RETURN))) * 4.0f));
			// vr_rv_ej_vel = s.velocity;
		}
		G->vr_rv_ej_vel = E (s)->velocity;
		// s.avelocity = '0 1 0' * (crandom() * 300) + '1 0 0' * (crandom() * 300);
		t3 = qc::crandom () * 300.0f;
		v9 = glm::vec3 (0.0f, 1.0f, 0.0f) * t3;
		t3 = qc::crandom () * 300.0f;
		v9 = v9 + (glm::vec3 (1.0f, 0.0f, 0.0f) * t3);
		Ent (s).set (&qfields::avelocity, v9);
		// s.flags = s.flags - (s.flags & FL_ONGROUND);
		t3 = E (s)->flags - (float)((int)E (s)->flags & (int)G->FL_ONGROUND_);
		Ent (s).set (&qfields::flags, t3);
		// }
		i = i + 1.0f;
	}
	// vr_rv_ej_spent += spent;
	G->vr_rv_ej_spent = G->vr_rv_ej_spent + spent;
	// vr_rv_ej_live += live;
	G->vr_rv_ej_live = G->vr_rv_ej_live + live;
	// vr_rv_lasthow = xHow;
	G->vr_rv_lasthow = xHow;
	// VR_Reload_Log(sprintf("the revolver (hand %g): its shells out by %s: %g spent, %g live", xHand, xHow, spent, live));
	qc::VR_Reload_Log (
	    Str (Str (QI (bi::sprintf (qstr::the_revolver_hand_g_its_shells, xHand, xHow, spent, live).bits ()))));
	// };
}

// vr_revolver.qc:625
float VR_Revolver_EjectReady (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_EjectReady);
	float t1 = F (83120); // (read before written on a path: the VM's slot)
	float t0;
	// return !cvar_hget(cvarh_vr_revolver_spent_first) || time >= h.rvh_rod;
	t0 = !qbi::cvar_hget (G->cvarh_vr_revolver_spent_first);
	if (!QI (t0))
	{
		t1 = G->time >= E (h)->rvh_rod;
	}
	return t0 || t1;
}

// vr_revolver.qc:632
float VR_Revolver_LoadInto (float xGunHand, Ent xRound, float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_LoadInto);
	float xHand, i, ternary, ternary_77506, j, n, clip, t2, t4, t6;
	int g_, ternary_77507, rh, ternary_77512, ternary_77513, ternary_77514;
	// float xHand = VRGetOtherHand(xGunHand);
	xHand = (G->cVR_OffHand * (xGunHand != G->cVR_OffHand)) + (xGunHand == G->cVR_OffHand);
	// entity g = VRGetEntWeaponInst(self, xGunHand);
	g_ = qc::VRGetEntWeaponInst (G->self, xGunHand).ofs ();
	// if(!g)
	if (!g_)
	{
		// return FALSE;
		return 0.0f;
	}
	// float i = g.wi_rv_open ? VR_Revolver_ChamberFor(xGunHand, g, VR_Reload_RoundRef(xRound)) : -1;
	if (E (g_)->wi_rv_open != 0.0f)
	{
		QSETV (OFS_RETURN, qc::VR_Reload_RoundRef (xRound));
		t2 = qc::VR_Revolver_ChamberFor (game::self (), xGunHand, Ent (g_), QV (OFS_RETURN));
		ternary = t2;
	}
	else
	{
		ternary = -1.0f;
	}
	i = ternary;
	// if(i < 0)
	if (i < 0.0f)
	{
		// if(!xRound.vr_ammo_full)
		if (!QI (E (xRound)->vr_ammo_full))
		{
			// xRound.vr_ammo_full = TRUE;
			xRound.set (&qfields::vr_ammo_full, G->TRUE_);
			// VR_Reload_Haptic(self, xHeld ? xHand : xGunHand, 0.06, 40, 0.6);
			if (xHeld != 0.0f)
			{
				ternary_77506 = xHand;
			}
			else
			{
				ternary_77506 = xGunHand;
			}
			qc::VR_Reload_Haptic (G->self, ternary_77506, 0.0599999987f, 40.0f, 0.600000024f);
			// VR_Reload_Sound(self, VRGetGunChannel(xGunHand), "vr/reload_blocked.wav", 1);
			qc::VR_Reload_Sound (G->self,
			                     (xGunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xGunHand == G->cVR_OffHand)),
			                     qstr::vr_reload_blocked_wav,
			                     1.0f);
			// VR_Reload_Log(g.wi_rv_open ? "the revolver's chambers are full" : "the revolver is shut: swing its cylinder out first");
			if (E (g_)->wi_rv_open != 0.0f)
			{
				ternary_77507 = qstr::the_revolver_s_chambers_are_full.id ();
			}
			else
			{
				ternary_77507 = qstr::the_revolver_is_shut_swing_its.id ();
			}
			qc::VR_Reload_Log (Str (ternary_77507));
		}
		// return FALSE;
		return 0.0f;
	}
	// VR_Revolver_SetChamber(g, i, 1);
	qc::VR_Revolver_SetChamber (Ent (g_), i, 1.0f);
	// float j = -1;
	j = -1.0f;
	// if(xRound.vr_ammo_count >= 2 && cvar_hget(cvarh_vr_revolver_shell_pairs))
	t4 = E (xRound)->vr_ammo_count >= 2.0f;
	if (QI (t4))
	{
		F (OFS_RETURN) = bi::clientpref (G->self, G->cvarh_vr_revolver_shell_pairs);
	}
	if (t4 && F (OFS_RETURN))
	{
		// j = VR_Revolver_ChamberFor(xGunHand, g, VR_Reload_RoundRef(xRound));
		j = qc::VR_Revolver_ChamberFor (game::self (), xGunHand, Ent (g_), qc::VR_Reload_RoundRef (xRound));
	}
	// float n = 1;
	n = 1.0f;
	// if(j >= 0)
	if (j >= 0.0f)
	{
		// VR_Revolver_SetChamber(g, j, 1);
		qc::VR_Revolver_SetChamber (Ent (g_), j, 1.0f);
		// n = 2;
		n = 2.0f;
	}
	// entity rh = VR_Revolver_Hand(self, xGunHand);
	rh = qc::VR_Revolver_Hand (G->self, xGunHand).ofs ();
	// if(rh) { rh.rvh_held_at = rh.rvh_loaded_at = time; } // (no spin from the swipe away after it, nor a push out: vr_revolver_spin_hold)
	if (rh)
	{
		Ent (rh).set (&qfields::rvh_loaded_at, G->time);
		Ent (rh).set (&qfields::rvh_held_at, G->time);
	}
	// float clip = VRGetEntWeaponClip(self, xGunHand);
	clip = qc::VRGetEntWeaponClip (G->self, xGunHand);
	// VRSetEntWeaponClip(self, xGunHand, clip + n);
	qc::VRSetEntWeaponClip (G->self, xGunHand, clip + n);
	// xRound.vr_ammo_count = xRound.vr_ammo_count - n;
	xRound.set (&qfields::vr_ammo_count, E (xRound)->vr_ammo_count - n);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged (G->self);
	// VR_Reload_ShellsIn(self, VRGetGunChannel(xGunHand), n);
	qc::VR_Reload_ShellsIn (G->self, (xGunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xGunHand == G->cVR_OffHand)), n);
	// if(xHeld)
	if (xHeld != 0.0f)
	{
		// VR_Reload_Haptic(self, xHand, 0.05, 160, 0.8); // the shell pushed home
		qc::VR_Reload_Haptic (G->self, xHand, 0.0500000007f, 160.0f, 0.800000012f);
	}
	// VR_Reload_Haptic(self, xGunHand, 0.06, 80, 0.6);
	qc::VR_Reload_Haptic (G->self, xGunHand, 0.0599999987f, 80.0f, 0.600000024f);
	// vr_rv_loaded += n;
	G->vr_rv_loaded = G->vr_rv_loaded + n;
	// vr_rv_lastch = i;
	G->vr_rv_lastch = i;
	// vr_rv_lastch2 = j;
	G->vr_rv_lastch2 = j;
	// VR_Reload_Log(sprintf("%s into the revolver's chamber %g%s (hand %g%s): %s, %g in the reserve", n == 2 ? "a pair" : "a shell",
	if (n == 2.0f)
	{
		ternary_77512 = qstr::a_pair.id ();
	}
	else
	{
		ternary_77512 = qstr::a_shell.id ();
		// i, n == 2 ? sprintf(" and %g", j) : "", xGunHand, xHeld ? "" : ", a loose one by contact", VR_Revolver_Desc(g),
	}
	if (n == 2.0f)
	{
		t6 = bi::sprintf (qstr::and_g, j).bits ();
		ternary_77513 = QI (t6);
	}
	else
	{
		ternary_77513 = qstr::empty.id ();
	}
	if (xHeld != 0.0f)
	{
		ternary_77514 = qstr::empty.id ();
	}
	else
	{
		ternary_77514 = qstr::a_loose_one_by_contact.id ();
	}
	// VR_AmmoUtil_GetAmmoCountByAmmoId(self, AID_SHELLS)));
	t6 = qc::VR_Revolver_Desc (Ent (g_)).bits ();
	F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, G->TRUE_);
	qc::VR_Reload_Log (Str (Str (QI (
	    bi::sprintf (qstr::s_into_the_revolver_s_chamber, ternary_77512, i, ternary_77513, xGunHand, ternary_77514, t6, F (OFS_RETURN))
	        .bits ()))));
	// if(VR_Revolver_Count(g, 0) == 0)
	t6 = qc::VR_Revolver_Count (Ent (g_), 0.0f) == 0.0f;
	if (QI (t6))
	{
		// VR_Reload_Sound(self, CHAN_AUTO, "vr/reload_full.wav", 0.8);
		qc::VR_Reload_Sound (G->self, G->cVR_OffHand, qstr::vr_reload_full_wav, 0.800000012f);
		// VR_Reload_Log("the revolver's chambers are full now");
		qc::VR_Reload_Log (qstr::the_revolver_s_chambers_are_full_2);
	}
	// if(n == 2)
	if (n == 2.0f)
	{
		// VR_Reload_SetModel(xRound);
		qc::VR_Reload_SetModel (xRound);
		// collectfx(xHand, world, QVR_CFX_INTO_CHAMBER + j, xRound.modelindex, xRound.origin, xRound.angles);
		bi::collectfx (xHand,
		               G->world,
		               G->QVR_CFX_INTO_CHAMBER_ + j,
		               E (xRound)->modelindex,
		               E (xRound)->origin,
		               E (xRound)->angles);
	}
	// if(xRound.vr_ammo_count <= 0)
	if (E (xRound)->vr_ammo_count <= 0.0f)
	{
		// collectfx(xHand, xRound, QVR_CFX_INTO_CHAMBER + i, xRound.modelindex, xRound.origin, xRound.angles); // (into its hole)
		bi::collectfx (xHand,
		               xRound,
		               G->QVR_CFX_INTO_CHAMBER_ + i,
		               E (xRound)->modelindex,
		               E (xRound)->origin,
		               E (xRound)->angles);
		// if(xHeld)
		if (xHeld != 0.0f)
		{
			// VR_Hand_Release(self, xHand, "revolver");
			qc::VR_Hand_Release (G->self, xHand, qstr::revolver);
			// xRound.carry_player = world;
			xRound.set (&qfields::carry_player, G->world);
		}
		// remove(xRound);
		bi::remove (xRound);
		// return TRUE;
		return G->TRUE_;
	}
	// VR_Reload_SetModel(xRound); // (a pair's other shell, still in the fingers)
	qc::VR_Reload_SetModel (xRound);
	// collectfx(xHand, world, QVR_CFX_INTO_CHAMBER + i, xRound.modelindex, xRound.origin, xRound.angles);
	bi::collectfx (xHand, G->world, G->QVR_CFX_INTO_CHAMBER_ + i, E (xRound)->modelindex, E (xRound)->origin, E (xRound)->angles);
	// return FALSE;
	return 0.0f;
}

// vr_revolver.qc:716
float VR_Revolver_FlickForce (float xRoll, float xAlong)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_FlickForce);
	float s, ternary, help, t0;
	// float s = xRoll < 0 ? -1 : 1;
	if (xRoll < 0.0f)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	s = ternary;
	// float help = max(0, cvar_hget(cvarh_vr_revolver_flick_hand_weight)) * max(0, xAlong * s);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_flick_hand_weight);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = xAlong * s;
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (245039, 2, 58); // max
	help = t0 * F (OFS_RETURN);
	// return xRoll + s * min(fabs(xRoll) * max(0, cvar_hget(cvarh_vr_revolver_flick_hand_cap)), help);
	t0 = qbi::fabs (xRoll);
	t0 = s * qbi::min_ (t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_flick_hand_cap)), help);
	return xRoll + t0;
}

// vr_revolver.qc:727
float VR_Revolver_FlickRate (Ent h, float xRate, float xDt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_FlickRate);
	float needO, needC, sus, winO, winC, t0;
	int t1;
	// float needO = max(1, cvar_hget(cvarh_vr_revolver_open_flick_speed));
	needO = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_speed));
	// float needC = max(1, cvar_hget(cvarh_vr_revolver_close_flick_speed));
	needC = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_revolver_close_flick_speed));
	// float sus = min(1, max(0, cvar_hget(cvarh_vr_revolver_flick_sustain)));
	sus = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_flick_sustain)));
	// float winO = cvar_hget(cvarh_vr_revolver_open_flick_time);
	winO = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_time);
	// float winC = cvar_hget(cvarh_vr_revolver_close_flick_time);
	winC = qbi::cvar_hget (G->cvarh_vr_revolver_close_flick_time);
	// if(xRate > needO * sus)
	if (xRate > (needO * sus))
	{
		// h.rvh_fot = h.rvh_fot + xDt;
		t1 = QCPP_ADDRESS (h, fld::rvh_fot, 245087);
		QCPP_STOREP (t1, QI (E (h)->rvh_fot + xDt));
		// if(winO > 0 && h.rvh_fot > winO)
		t0 = winO > 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (h)->rvh_fot > winO);
		}
		if (t0 && QF (t1))
		{
			// h.rvh_fo = h.rvh_fop = 0;
			h.set (&qfields::rvh_fop, 0.0f);
			h.set (&qfields::rvh_fo, 0.0f);
			// h.rvh_fot = xDt;
			h.set (&qfields::rvh_fot, xDt);
		}
		// h.rvh_fo = h.rvh_fo + xRate * xDt;
		t0 = E (h)->rvh_fo + (xRate * xDt);
		h.set (&qfields::rvh_fo, t0);
		// h.rvh_fop = max(h.rvh_fop, xRate);
		h.set (&qfields::rvh_fop, qbi::max_ (E (h)->rvh_fop, xRate));
		// else
		// h.rvh_fo = h.rvh_fop = h.rvh_fot = 0;
	}
	else
	{
		h.set (&qfields::rvh_fot, 0.0f);
		h.set (&qfields::rvh_fop, 0.0f);
		h.set (&qfields::rvh_fo, 0.0f);
		// if(-xRate > needC * sus)
	}
	t1 = QI (needC * sus);
	if ((0.0f - xRate) > QF (t1))
	{
		// h.rvh_fct = h.rvh_fct + xDt;
		t1 = QCPP_ADDRESS (h, fld::rvh_fct, 245124);
		QCPP_STOREP (t1, QI (E (h)->rvh_fct + xDt));
		// if(winC > 0 && h.rvh_fct > winC)
		t0 = winC > 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (h)->rvh_fct > winC);
		}
		if (t0 && QF (t1))
		{
			// h.rvh_fc = h.rvh_fcp = 0;
			h.set (&qfields::rvh_fcp, 0.0f);
			h.set (&qfields::rvh_fc, 0.0f);
			// h.rvh_fct = xDt;
			h.set (&qfields::rvh_fct, xDt);
		}
		// h.rvh_fc = h.rvh_fc - xRate * xDt;
		t0 = E (h)->rvh_fc - (xRate * xDt);
		t1 = QCPP_ADDRESS (h, fld::rvh_fc, 245141);
		QCPP_STOREP (t1, QI (t0));
		// h.rvh_fcp = max(h.rvh_fcp, -xRate);
		h.set (&qfields::rvh_fcp, qbi::max_ (E (h)->rvh_fcp, 0.0f - xRate));
		// else
		// h.rvh_fc = h.rvh_fcp = h.rvh_fct = 0;
	}
	else
	{
		h.set (&qfields::rvh_fct, 0.0f);
		h.set (&qfields::rvh_fcp, 0.0f);
		h.set (&qfields::rvh_fc, 0.0f);
		// if(h.rvh_fo >= max(0, cvar_hget(cvarh_vr_revolver_open_flick_angle)) && h.rvh_fop >= needO)
	}
	t0 = E (h)->rvh_fo;
	t0 = t0 >= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_angle));
	if (QI (t0))
	{
		t1 = QI (E (h)->rvh_fop >= needO);
	}
	if (t0 && QF (t1))
	{
		// vr_rv_lasthow = sprintf("a flick (%.0f deg at %.0f deg/s)", h.rvh_fo, h.rvh_fop);
		G->vr_rv_lasthow = game::Str (bi::sprintf (qstr::a_flick_0f_deg_at_0f, E (h)->rvh_fo, E (h)->rvh_fop).id ());
		// h.rvh_fo = h.rvh_fop = h.rvh_fot = 0;
		h.set (&qfields::rvh_fot, 0.0f);
		h.set (&qfields::rvh_fop, 0.0f);
		h.set (&qfields::rvh_fo, 0.0f);
		// return 1;
		return 1.0f;
	}
	// if(h.rvh_fc >= max(0, cvar_hget(cvarh_vr_revolver_close_flick_angle)) && h.rvh_fcp >= needC)
	t0 = E (h)->rvh_fc;
	t0 = t0 >= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_close_flick_angle));
	if (QI (t0))
	{
		t1 = QI (E (h)->rvh_fcp >= needC);
	}
	if (t0 && QF (t1))
	{
		// vr_rv_lasthow = sprintf("a flick (%.0f deg at %.0f deg/s)", h.rvh_fc, h.rvh_fcp);
		G->vr_rv_lasthow = game::Str (bi::sprintf (qstr::a_flick_0f_deg_at_0f, E (h)->rvh_fc, E (h)->rvh_fcp).id ());
		// h.rvh_fc = h.rvh_fcp = h.rvh_fct = 0;
		h.set (&qfields::rvh_fct, 0.0f);
		h.set (&qfields::rvh_fcp, 0.0f);
		h.set (&qfields::rvh_fc, 0.0f);
		// return -1;
		return -1.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_revolver.qc:781
float VR_Revolver_ArmShare (Ent h)
{
	const FnFrame frame (fnum::VR_Revolver_ArmShare);
	float all, ternary;
	// float all = h.rvh_arm + h.rvh_wrist;
	all = E (h)->rvh_arm + E (h)->rvh_wrist;
	// return all > 0 ? h.rvh_arm / all : 0;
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
	float t1 = F (83132); // (read before written on a path: the VM's slot)
	float most, hold, t0;
	// float most = cvar_hget(cvarh_vr_revolver_open_flick_arm_share);
	most = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_arm_share);
	// if(most >= 1)
	if (most >= 1.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// float hold = max(0, cvar_hget(cvarh_vr_revolver_open_swing_hold));
	hold = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_open_swing_hold));
	// if(xShare > most)
	if (xShare > most)
	{
		// h.rvh_swing = time;
		h.set (&qfields::rvh_swing, G->time);
		// return TRUE;
		return G->TRUE_;
	}
	// return (h.rvh_swing > 0 && time < h.rvh_swing + hold) || (xBlowAgo >= 0 && xBlowAgo < hold);
	t0 = E (h)->rvh_swing > 0.0f;
	if (QI (t0))
	{
		t1 = G->time < (E (h)->rvh_swing + hold);
	}
	t0 = t0 && t1;
	if (!QI (t0))
	{
		t1 = (xBlowAgo >= 0.0f) && (xBlowAgo < hold);
	}
	return t0 || t1;
}

// vr_revolver.qc:815
float VR_Revolver_Flick (Ent self, Ent h, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_Flick);
	float roll, lever, span, keep, ternary_77517, t0, t1, t2, t3;
	glm::vec3 up, side, ternary, hv;
	// if(!VR_HandMotionTracked(self, xHand))
	t0 = qc::VR_HandMotionTracked (self, xHand);
	if (!QI (t0))
	{
		// h.rvh_upok = FALSE;
		h.set (&qfields::rvh_upok, 0.0f);
		// vr_rv_rollrate = vr_rv_turnrate = 0;
		G->vr_rv_turnrate = 0.0f;
		G->vr_rv_rollrate = 0.0f;
		// h.rvh_arm = h.rvh_wrist = 0;
		h.set (&qfields::rvh_wrist, 0.0f);
		h.set (&qfields::rvh_arm, 0.0f);
		// return VR_Revolver_FlickRate(h, 0, frametime);
		return qc::VR_Revolver_FlickRate (h, 0.0f, G->frametime);
	}
	// makevectors(VRGetEntHandRot(self, xHand));
	bi::makevectors (
	    (self->handrot * float (xHand != G->cVR_OffHand)) + (self->offhandrot * float (xHand == G->cVR_OffHand)));
	// vector up = v_up;
	up = G->v_up;
	// vector side = xHand == cVR_OffHand ? v_right : -v_right;
	if (xHand == G->cVR_OffHand)
	{
		ternary = G->v_right;
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right;
	}
	side = ternary;
	// float roll = 0;
	roll = 0.0f;
	// vr_rv_turnrate = 0;
	G->vr_rv_turnrate = 0.0f;
	// if(h.rvh_upok && frametime > 0)
	t1 = E (h)->rvh_upok;
	t2 = G->frametime > 0.0f;
	if (t1 && t2)
	{
		// roll = atan2(up * h.rvh_side, up * h.rvh_up) * 57.29578 / frametime;
		t1 = qdot (up, E (h)->rvh_side);
		t2 = qdot (up, E (h)->rvh_up);
		t1 = bi::atan2 (t1, t2) * 57.2957802f;
		roll = t1 / G->frametime;
		// vr_rv_turnrate = max(vlen(up - h.rvh_up), vlen(v_forward - h.rvh_fwd)) * 57.29578 / frametime;
		t1 = qbi::vlen (up - E (h)->rvh_up);
		t1 = qbi::max_ (t1, qbi::vlen (G->v_forward - E (h)->rvh_fwd)) * 57.2957802f;
		G->vr_rv_turnrate = t1 / G->frametime;
	}
	// h.rvh_up = up;
	h.set (&qfields::rvh_up, up);
	// h.rvh_side = side;
	h.set (&qfields::rvh_side, side);
	// h.rvh_fwd = v_forward;
	h.set (&qfields::rvh_fwd, G->v_forward);
	// h.rvh_upok = TRUE;
	h.set (&qfields::rvh_upok, G->TRUE_);
	// vr_rv_rollrate = roll;
	G->vr_rv_rollrate = roll;
	// if(fabs(vr_rv_rollrate) > fabs(vr_rv_rollmax))
	t1 = qbi::fabs (G->vr_rv_rollrate);
	t1 = t1 > qbi::fabs (G->vr_rv_rollmax);
	if (QI (t1))
	{
		// vr_rv_rollmax = vr_rv_rollrate;
		G->vr_rv_rollmax = G->vr_rv_rollrate;
	}
	// if(cvar_hget(cvarh_vr_reload_debug) >= 2 && fabs(vr_rv_rollrate) > 60)
	t1 = qbi::cvar_hget (G->cvarh_vr_reload_debug) >= 2.0f;
	if (QI (t1))
	{
		t2 = qbi::fabs (G->vr_rv_rollrate) > 60.0f;
	}
	if (t1 && t2)
	{
		// dprint(sprintf("revolver: hand %g's wrist rolls %.0f deg/s towards the cylinder's side\n", xHand, vr_rv_rollrate));
		bi::dprint (bi::sprintf (qstr::revolver_hand_g_s_wrist_rolls, xHand, G->vr_rv_rollrate));
	}
	// vector hv = VRGetEntHandVel(self, xHand);
	hv = (self->handvel * float (xHand != G->cVR_OffHand)) + (self->offhandvel * float (xHand == G->cVR_OffHand));
	// float lever = max(0, cvar_hget(cvarh_vr_revolver_flick_wrist_lever));
	lever = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_flick_wrist_lever));
	// float span = cvar_hget(cvarh_vr_revolver_flick_motion_time);
	span = qbi::cvar_hget (G->cvarh_vr_revolver_flick_motion_time);
	// float keep = span > 0 ? max(0, 1 - frametime / span) : 0;
	if (span > 0.0f)
	{
		t2 = qbi::max_ (0.0f, 1.0f - (G->frametime / span));
		ternary_77517 = t2;
	}
	else
	{
		ternary_77517 = 0.0f;
	}
	keep = ternary_77517;
	// h.rvh_arm = h.rvh_arm * keep + max(0, vlen(hv) - vr_rv_turnrate / 57.29578 * lever) * frametime;
	t2 = E (h)->rvh_arm * keep;
	t2 = t2 + (qbi::max_ (0.0f, qbi::vlen (hv) - ((G->vr_rv_turnrate / 57.2957802f) * lever)) * G->frametime);
	h.set (&qfields::rvh_arm, t2);
	// h.rvh_wrist = h.rvh_wrist * keep + fabs(roll) / 57.29578 * lever * frametime;
	t2 = E (h)->rvh_wrist * keep;
	t3 = qbi::fabs (roll) / 57.2957802f;
	t2 = t2 + ((t3 * lever) * G->frametime);
	h.set (&qfields::rvh_wrist, t2);
	// return VR_Revolver_FlickRate(h, VR_Revolver_FlickForce(vr_rv_rollrate, hv * side), frametime);
	F (OFS_RETURN) = qc::VR_Revolver_FlickForce (G->vr_rv_rollrate, qdot (hv, side));
	return qc::VR_Revolver_FlickRate (h, F (OFS_RETURN), G->frametime);
}

// vr_revolver.qc:869
float VR_Revolver_PushStep (Ent h, float xSpeed, float xOff, float xTurn, float xDt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_PushStep);
	float turn, leak, t0;
	int t1;
	// float turn = cvar_hget(cvarh_vr_revolver_eject_turn);
	turn = qbi::cvar_hget (G->cvarh_vr_revolver_eject_turn);
	// float leak = max(0, 1 - xDt / max(0.02, cvar_hget(cvarh_vr_revolver_eject_window)));
	t0 = xDt / qbi::max_ (0.0199999996f, qbi::cvar_hget (G->cvarh_vr_revolver_eject_window));
	leak = qbi::max_ (0.0f, 1.0f - t0);
	// h.rvh_ejrun = h.rvh_ejrun * leak;
	h.set (&qfields::rvh_ejrun, E (h)->rvh_ejrun * leak);
	// h.rvh_ejpeak = h.rvh_ejpeak * leak;
	t1 = QCPP_ADDRESS (h, fld::rvh_ejpeak, 245419);
	QCPP_STOREP (t1, QI (E (h)->rvh_ejpeak * leak));
	// if(xSpeed > 0 && xOff <= cvar_hget(cvarh_vr_revolver_eject_cone) && (turn <= 0 || xTurn <= turn))
	t0 = xSpeed > 0.0f;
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
		// h.rvh_ejrun = h.rvh_ejrun + xSpeed * xDt;
		t0 = E (h)->rvh_ejrun + (xSpeed * xDt);
		h.set (&qfields::rvh_ejrun, t0);
		// h.rvh_ejpeak = max(h.rvh_ejpeak, xSpeed);
		h.set (&qfields::rvh_ejpeak, qbi::max_ (E (h)->rvh_ejpeak, xSpeed));
		// h.rvh_ejframes++;
		t1 = QCPP_ADDRESS (h, fld::rvh_ejframes, 245445);
		QCPP_STOREP (t1, QI (E (h)->rvh_ejframes + 1.0f));
		// else if(xSpeed < 0)
	}
	else if (xSpeed < 0.0f)
	{
		// h.rvh_ejrun = max(0, h.rvh_ejrun + xSpeed * xDt);
		t1 = QI (xSpeed * xDt);
		h.set (&qfields::rvh_ejrun, qbi::max_ (0.0f, E (h)->rvh_ejrun + QF (t1)));
	}
	// if(h.rvh_ejrun < 0.002)
	if (E (h)->rvh_ejrun < 0.00200000009f)
	{
		// h.rvh_ejframes = 0;
		h.set (&qfields::rvh_ejframes, 0.0f);
	}
	// return h.rvh_ejframes >= 2 && h.rvh_ejpeak >= max(0.05, cvar_hget(cvarh_vr_revolver_eject_speed)) &&
	t0 = E (h)->rvh_ejframes >= 2.0f;
	if (QI (t0))
	{
		t1 = QI (E (h)->rvh_ejpeak);
		t1 = QI (QF (t1) >= qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_revolver_eject_speed)));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// h.rvh_ejrun >= cvar_hget(cvarh_vr_revolver_eject_travel);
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
	float speed, off;
	glm::vec3 way;
	// VR_Revolver_Frame(xHand);
	qc::VR_Revolver_Frame (self, xHand);
	// vr_rv_push = VRGetEntHandVel(self, xHand);
	G->vr_rv_push = (self->handvel * float (xHand != G->cVR_OffHand)) +
	                (self->offhandvel * float (xHand == G->cVR_OffHand));
	// vector way = -vr_rv_axis;
	way = glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_rv_axis;
	// float speed = vr_rv_push * way;
	speed = qdot (G->vr_rv_push, way);
	// if(speed > vr_rv_pushmax)
	if (speed > G->vr_rv_pushmax)
	{
		// vr_rv_pushmax = speed;
		G->vr_rv_pushmax = speed;
		// vr_rv_pushturn = vr_rv_turnrate;
		G->vr_rv_pushturn = G->vr_rv_turnrate;
	}
	// float off = atan2(vlen(vr_rv_push - way * speed), speed) * 57.29578;
	off = bi::atan2 (qbi::vlen (G->vr_rv_push - (way * speed)), speed) * 57.2957802f;
	// return VR_Revolver_PushStep(h, speed, off, vr_rv_turnrate, frametime);
	return qc::VR_Revolver_PushStep (h, speed, off, G->vr_rv_turnrate, G->frametime);
}

// vr_revolver.qc:915
void VR_Revolver_OtherHand (float xHand, Ent h, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_OtherHand);
	const Ent self = game::self ();
	float other, half, along, rr, radius, vt, sense, ternary, w, most, t2, t5, t6;
	glm::vec3 hp, rel, tip, mid, d, radial, home, t, v9;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// if(!VRIsHandEmpty(self, other))
	t2 = qc::VRIsHandEmpty (G->self, other);
	if (!QI (t2))
	{
		// h.rvh_held_at = time; // (a shell in it: its swipe away after loading spins nothing, vr_revolver_spin_hold)
		h.set (&qfields::rvh_held_at, G->time);
		// return;
		return;
	}
	// if(!VR_Revolver_Frame(xHand))
	t2 = qc::VR_Revolver_Frame (self, xHand);
	if (!QI (t2))
	{
		// return;
		return;
	}
	// vector hp = VRGetEntHandPos(self, other);
	hp = (self->handpos * float (other != G->cVR_OffHand)) + (self->offhandpos * float (other == G->cVR_OffHand));
	// vector rel = VRGetEntHandVel(self, other) - VRGetEntHandVel(self, xHand); // (m/s)
	v9 = (self->handvel * float (other != G->cVR_OffHand)) + (self->offhandvel * float (other == G->cVR_OffHand));
	rel = v9 - ((self->handvel * float (xHand != G->cVR_OffHand)) + (self->offhandvel * float (xHand == G->cVR_OffHand)));
	// vector tip = vr_rv_port + vr_rv_axis * (RV_ROD_TIP * RV_SCALE);
	tip = G->vr_rv_port + (G->vr_rv_axis * 2.43899989f);
	// if(cvar_hget(cvarh_vr_revolver_eject_rod) && VR_Revolver_Count(r, 0) < RV_CHAMBERS && VR_Revolver_EjectReady(h) &&
	t5 = qbi::cvar_hget (G->cvarh_vr_revolver_eject_rod);
	t6 = t5 != 0.0f;
	if (QI (t6))
	{
		F (OFS_RETURN) = qc::VR_Revolver_Count (r, 0.0f);
		t6 = F (OFS_RETURN) < G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	t5 = (t5 && t6) && qc::VR_Revolver_EjectReady (h);
	if (QI (t5))
	{
		// vlen(hp - tip) <= cvar_hget(cvarh_vr_revolver_eject_rod_reach) &&
		t6 = qbi::vlen (hp - tip);
		t6 = t6 <= qbi::cvar_hget (G->cvarh_vr_revolver_eject_rod_reach);
	}
	t5 = t5 && t6;
	if (QI (t5))
	{
		// rel * -vr_rv_axis >= cvar_hget(cvarh_vr_revolver_eject_rod_speed))
		t6 = qdot (rel, glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_rv_axis);
		t6 = t6 >= qbi::cvar_hget (G->cvarh_vr_revolver_eject_rod_speed);
	}
	if (t5 && t6)
	{
		// VR_Revolver_Eject(xHand, r, sprintf("the ejector rod pushed (%.2f m/s)", rel * -vr_rv_axis), '0 0 0');
		bi::sprintf (qstr::the_ejector_rod_pushed_2f_m, qdot (rel, glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_rv_axis));
		qc::VR_Revolver_Eject (xHand, r, Str (Str (QI (F (OFS_RETURN)))), glm::vec3 (0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// float half = RV_CYL_LEN * 0.5 * RV_SCALE;
	half = 0.99000001f;
	// vector mid = vr_rv_port + vr_rv_axis * half;
	mid = G->vr_rv_port + (G->vr_rv_axis * half);
	// vector d = hp - mid;
	d = hp - mid;
	// float along = d * vr_rv_axis;
	along = qdot (d, G->vr_rv_axis);
	// vector radial = d - vr_rv_axis * along;
	radial = d - (G->vr_rv_axis * along);
	// float rr = vlen(radial);
	rr = qbi::vlen (radial);
	// float radius = RV_CYL_RADIUS * RV_SCALE;
	radius = 1.01249993f;
	// if(fabs(along) > half + 1 || rr > radius + max(0, cvar_hget(cvarh_vr_revolver_hand_reach)))
	t5 = qbi::fabs (along) > (half + 1.0f);
	if (!QI (t5))
	{
		t6 = radius + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_hand_reach));
		t6 = rr > t6;
	}
	if (t5 || t6)
	{
		// return;
		return;
	}
	// vector home = normalize(vr_rv_left * -0.137 + vr_rv_up * 0.99);
	home = qbi::normalize ((G->vr_rv_left * -0.136999995f) + (G->vr_rv_up * 0.99000001f));
	// if(cvar_hget(cvarh_vr_revolver_close_push) && rel * home >= cvar_hget(cvarh_vr_revolver_close_push_speed) && d * home < 0)
	t5 = qbi::cvar_hget (G->cvarh_vr_revolver_close_push);
	t6 = t5 != 0.0f;
	if (QI (t6))
	{
		t6 = qdot (rel, home);
		t6 = t6 >= qbi::cvar_hget (G->cvarh_vr_revolver_close_push_speed);
	}
	if ((t5 && t6) && qdot (d, home) < 0.0f)
	{
		// VR_Revolver_Close(xHand, r, sprintf("a push from below (%.2f m/s)", rel * home));
		bi::sprintf (qstr::a_push_from_below_2f_m, qdot (rel, home));
		qc::VR_Revolver_Close (xHand, r, Str (Str (QI (F (OFS_RETURN)))));
		// return;
		return;
	}
	// if(!cvar_hget(cvarh_vr_revolver_spin) || rr < 0.1 || time < h.rvh_spun + 0.2)
	t5 = !qbi::cvar_hget (G->cvarh_vr_revolver_spin);
	t6 = rr < 0.100000001f;
	if ((t5 || t6) || G->time < (E (h)->rvh_spun + 0.200000003f))
	{
		// return;
		return;
	}
	// vector t = VR_Cross(vr_rv_axis, radial * (1 / rr)); // (a turn's way there, right-handed about the axis in the world)
	t = qc::VR_Cross (G->vr_rv_axis, radial * (1.0f / rr));
	// float vt = rel * t;
	vt = qdot (rel, t);
	// if(fabs(vt) < cvar_hget(cvarh_vr_revolver_spin_speed))
	t5 = qbi::fabs (vt);
	t5 = t5 < qbi::cvar_hget (G->cvarh_vr_revolver_spin_speed);
	if (QI (t5))
	{
		// return;
		return;
	}
	// if(time < h.rvh_held_at + max(0, cvar_hget(cvarh_vr_revolver_spin_hold)))
	t5 = E (h)->rvh_held_at;
	t5 = t5 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_spin_hold));
	if (G->time < t5)
	{
		// if(time > vr_rv_spinrefused + 0.5)
		if (G->time > (G->vr_rv_spinrefused + 0.5f))
		{
			// VR_Reload_Log(sprintf("the revolver's cylinder: a swipe (%.2f m/s) right after loading, not spun", vt));
			qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::the_revolver_s_cylinder_a_swipe, vt).bits ()))));
		}
		// vr_rv_spinrefused = time;
		G->vr_rv_spinrefused = G->time;
		// vr_rv_refusals++;
		G->vr_rv_refusals = G->vr_rv_refusals + 1.0f;
		// return;
		return;
	}
	// h.rvh_spun = time;
	h.set (&qfields::rvh_spun, G->time);
	// float sense = xHand == cVR_OffHand ? -1 : 1; // (the model's own sense: mirrored in the off hand)
	if (xHand == G->cVR_OffHand && !qc::reloadFreeGunOnNow ()) // (propguns: a prop's own sense, not mirrored)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	sense = ternary;
	// float w = vt * VRMetersToUnits() / radius * 57.29578 * max(0, cvar_hget(cvarh_vr_revolver_spin_mult)) * sense;
	t5 = vt * qc::VRMetersToUnits ();
	t5 = (t5 / radius) * 57.2957802f;
	t5 = t5 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_spin_mult));
	w = t5 * sense;
	// float most = max(60, cvar_hget(cvarh_vr_revolver_spin_max));
	most = qbi::max_ (60.0f, qbi::cvar_hget (G->cvarh_vr_revolver_spin_max));
	// r.wi_rv_spin = max(-most, min(most, r.wi_rv_spin + w));
	t5 = 0.0f - most;
	F (OFS_RETURN) = qbi::min_ (most, E (r)->wi_rv_spin + w);
	F (OFS_RETURN) = qbi::max_ (t5, F (OFS_RETURN));
	r.set (&qfields::wi_rv_spin, F (OFS_RETURN));
	// VR_RV_Sound(self, CHAN_AUTO, "vr/gadget_click_on.wav", 0.5, 70);
	qc::VR_RV_Sound (G->self, G->cVR_OffHand, qstr::vr_gadget_click_on_wav, 0.5f, 70.0f);
	// VR_Reload_Haptic(self, other, 0.04, 200, 0.4);
	qc::VR_Reload_Haptic (G->self, other, 0.0399999991f, 200.0f, 0.400000006f);
	// VR_Reload_Log(sprintf("the revolver's cylinder spun (a swipe at %.2f m/s): %.0f deg/s", vt, r.wi_rv_spin));
	qc::VR_Reload_Log (Str (Str (QI (bi::sprintf (qstr::the_revolver_s_cylinder_spun_a, vt, E (r)->wi_rv_spin).bits ()))));
	// };
}

// vr_revolver.qc:989
void VR_Revolver_SpinStep (Ent self, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_SpinStep);
	float t1 = F (83191); // (read before written on a path: the VM's slot)
	float w, slow, ternary, step, ternary_77504, t0;
	// if(!r.wi_rv_open)
	if (!QI (E (r)->wi_rv_open))
	{
		// r.wi_rv_spin = 0;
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
		// return;
		return;
	}
	// if(r.wi_rv_spin == 0 && r.wi_rv_ofs == 0)
	t0 = E (r)->wi_rv_spin == 0.0f;
	if (QI (t0))
	{
		t1 = E (r)->wi_rv_ofs == 0.0f;
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// float w = r.wi_rv_spin;
	w = E (r)->wi_rv_spin;
	// float slow = max(0, cvar_hget(cvarh_vr_revolver_spin_friction)) * frametime;
	slow = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_spin_friction)) * G->frametime;
	// w = w > 0 ? max(0, w - slow) : min(0, w + slow);
	if (w > 0.0f)
	{
		t0 = qbi::max_ (0.0f, w - slow);
		ternary = t0;
	}
	else
	{
		ternary = qbi::min_ (0.0f, w + slow);
	}
	w = ternary;
	// if(fabs(w) < 90)
	t0 = qbi::fabs (w) < 90.0f;
	if (QI (t0))
	{
		// w = 0;
		w = 0.0f;
		// float step = 240 * frametime;
		step = 240.0f * G->frametime;
		// if(fabs(r.wi_rv_ofs) <= step)
		t0 = qbi::fabs (E (r)->wi_rv_ofs) <= step;
		if (QI (t0))
		{
			// r.wi_rv_ofs = 0;
			r.set (&qfields::wi_rv_ofs, 0.0f);
			// sound(self, CHAN_AUTO, "gunclick.wav", 0.4, ATTN_NORM);
			qc::sound (self, G->cVR_OffHand, qstr::gunclick_wav, 0.400000006f, G->TRUE_);
			// else
			// r.wi_rv_ofs = r.wi_rv_ofs - step * (r.wi_rv_ofs > 0 ? 1 : -1);
		}
		else
		{
			t0 = E (r)->wi_rv_ofs;
			if (E (r)->wi_rv_ofs > 0.0f)
			{
				ternary_77504 = 1.0f;
			}
			else
			{
				ternary_77504 = -1.0f;
			}
			t0 = t0 - (step * ternary_77504);
			r.set (&qfields::wi_rv_ofs, t0);
			// r.wi_rv_ofs = r.wi_rv_ofs + w * frametime;
		}
	}
	t0 = E (r)->wi_rv_ofs + (w * G->frametime);
	r.set (&qfields::wi_rv_ofs, t0);
	// while(r.wi_rv_ofs > 30)
	for (;;)
	{
		frame.loop ();
		if (!(E (r)->wi_rv_ofs > 30.0f))
			break;
		// r.wi_rv_ofs = r.wi_rv_ofs - 60;
		r.set (&qfields::wi_rv_ofs, E (r)->wi_rv_ofs - 60.0f);
		// r.wi_rv_at = VR_RV_Wrap(r.wi_rv_at - 1);
		r.set (&qfields::wi_rv_at, qc::VR_RV_Wrap (E (r)->wi_rv_at - 1.0f));
	}
	// }
	// while(r.wi_rv_ofs < -30)
	for (;;)
	{
		frame.loop ();
		if (!(E (r)->wi_rv_ofs < -30.0f))
			break;
		// r.wi_rv_ofs = r.wi_rv_ofs + 60;
		r.set (&qfields::wi_rv_ofs, E (r)->wi_rv_ofs + 60.0f);
		// r.wi_rv_at = VR_RV_Wrap(r.wi_rv_at + 1);
		r.set (&qfields::wi_rv_at, qc::VR_RV_Wrap (E (r)->wi_rv_at + 1.0f));
	}
	// }
	// r.wi_rv_spin = w;
	r.set (&qfields::wi_rv_spin, w);
	// };
}

// vr_revolver.qc:1034
void VR_Revolver_ReloadFrame (float xHand, Ent h, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_ReloadFrame);
	const Ent self = game::self ();
	float t6 = F (77514); // (read before written on a path: the VM's slot)
	float t9 = F (77517); // (read before written on a path: the VM's slot)
	float sec, ternary, secEdge, flick, blowAgo, ternary_77507, t0, t5;
	// float sec = VRHasBit(self.vrbits0, xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_SECONDARY : QVR_VRBITS0_OFFHAND_SECONDARY);
	if (xHand == G->TRUE_)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_SECONDARY_;
	}
	else
	{
		ternary = G->QVR_VRBITS0_OFFHAND_SECONDARY_;
	}
	sec = !(!(float)((int)self->vrbits0 & (int)ternary));
	// float secEdge = sec && !h.rvh_sec;
	t0 = sec != 0.0f;
	if (QI (t0))
	{
		t0 = !E (h)->rvh_sec;
	}
	secEdge = sec && t0;
	// h.rvh_sec = sec;
	h.set (&qfields::rvh_sec, sec);
	// float flick = VR_Revolver_Flick(h, xHand);
	flick = qc::VR_Revolver_Flick (self, h, xHand);
	// if(VRGet2HAiming(self))
	if (!((!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_)) != 0.0f))
	{
		// flick = 0; // (both hands on it: the wrist's roll is the aim's)
		flick = 0.0f;
	}
	// float blowAgo = self.vr_blow_time > 0 ? time - self.vr_blow_time : -1;
	if (self->vr_blow_time > 0.0f)
	{
		ternary_77507 = G->time - self->vr_blow_time;
	}
	else
	{
		ternary_77507 = -1.0f;
	}
	blowAgo = ternary_77507;
	// vr_rv_armshare = VR_Revolver_ArmShare(h);
	G->vr_rv_armshare = qc::VR_Revolver_ArmShare (h);
	// if(flick > 0 && !r.wi_rv_open && VR_Revolver_SwingGuard(h, vr_rv_armshare, blowAgo))
	t5 = flick > 0.0f;
	if (QI (t5))
	{
		t6 = !E (r)->wi_rv_open;
	}
	t5 = t5 && t6;
	if (QI (t5))
	{
		F (OFS_RETURN) = qc::VR_Revolver_SwingGuard (h, G->vr_rv_armshare, blowAgo);
	}
	if (t5 && F (OFS_RETURN))
	{
		// if(cvar_hget(cvarh_vr_reload_debug))
		t5 = qbi::cvar_hget (G->cvarh_vr_reload_debug) != 0.0f;
		if (QI (t5))
		{
			// vr_rv_lasthow, vr_rv_armshare, h.rvh_arm, h.rvh_wrist, cvar_hget(cvarh_vr_revolver_open_flick_arm_share),
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick_arm_share);
			// cvar_hget(cvarh_vr_revolver_open_swing_hold)));
			t5 = F (OFS_RETURN);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_open_swing_hold);
			bi::dprint (bi::sprintf (qstr::revolver_s_refused_a_melee_swing,
			                         G->vr_rv_lasthow,
			                         G->vr_rv_armshare,
			                         E (h)->rvh_arm,
			                         E (h)->rvh_wrist,
			                         t5,
			                         F (OFS_RETURN)));
		}
		// vr_rv_swingrefused = vr_rv_swingrefused + 1;
		G->vr_rv_swingrefused = G->vr_rv_swingrefused + 1.0f;
		// flick = 0;
		flick = 0.0f;
		// else if(flick > 0 && !r.wi_rv_open)
	}
	else
	{
		t5 = flick > 0.0f;
		if (QI (t5))
		{
			t6 = !E (r)->wi_rv_open;
		}
		if (t5 && t6)
		{
			// vr_rv_lasthow = sprintf("%s, the arm's share %.2f", vr_rv_lasthow, vr_rv_armshare);
			G->vr_rv_lasthow = game::Str (
			    bi::sprintf (qstr::s_the_arm_s_share_2f, G->vr_rv_lasthow, G->vr_rv_armshare).id ());
		}
		// if(time < h.rvh_toggled + 0.3 || h.rvh_fire_at > 0)
	}
	t5 = G->time < (E (h)->rvh_toggled + 0.300000012f);
	if (!QI (t5))
	{
		t6 = E (h)->rvh_fire_at > 0.0f;
	}
	if (t5 || t6)
	{
		// return; // (just swung out or home; firing)
		return;
	}
	// if(!r.wi_rv_open)
	if (!QI (E (r)->wi_rv_open))
	{
		// if(secEdge && cvar_hget(cvarh_vr_revolver_open_button))
		if (secEdge != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_open_button);
		}
		if (secEdge && F (OFS_RETURN))
		{
			// VR_Revolver_Open(xHand, r, "the eject button");
			qc::VR_Revolver_Open (xHand, r, qstr::the_eject_button);
			// return;
			return;
		}
		// else if(flick > 0 && cvar_hget(cvarh_vr_revolver_open_flick))
		t5 = flick > 0.0f;
		if (QI (t5))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_revolver_open_flick);
		}
		if (t5 && F (OFS_RETURN))
		{
			// VR_Revolver_Open(xHand, r, vr_rv_lasthow);
			qc::VR_Revolver_Open (xHand, r, G->vr_rv_lasthow);
		}
		// return;
		return;
	}
	// if(secEdge)
	if (secEdge != 0.0f)
	{
		// if(cvar_hget(cvarh_vr_revolver_close_button))
		t5 = qbi::cvar_hget (G->cvarh_vr_revolver_close_button) != 0.0f;
		if (QI (t5))
		{
			// VR_Revolver_Close(xHand, r, "the button");
			qc::VR_Revolver_Close (xHand, r, qstr::the_button);
			// return;
			return;
		}
		// VR_Revolver_Eject(xHand, r, "the eject button", '0 0 0');
		qc::VR_Revolver_Eject (xHand, r, qstr::the_eject_button, glm::vec3 (0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// if(flick < 0)
	if (flick < 0.0f)
	{
		// VR_Revolver_Close(xHand, r, vr_rv_lasthow);
		qc::VR_Revolver_Close (xHand, r, G->vr_rv_lasthow);
		// return;
		return;
	}
	// if(VR_Revolver_Push(h, xHand) && VR_Revolver_Count(r, 0) < RV_CHAMBERS && !VRGet2HAiming(self) && VR_Revolver_EjectReady(h) &&
	t5 = qc::VR_Revolver_Push (self, h, xHand);
	t6 = t5 != 0.0f;
	if (QI (t6))
	{
		F (OFS_RETURN) = qc::VR_Revolver_Count (r, 0.0f);
		t6 = F (OFS_RETURN) < G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	t5 = t5 && t6;
	if (QI (t5))
	{
		t9 = !(!(!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_)));
	}
	t5 = (t5 && t9) && qc::VR_Revolver_EjectReady (h);
	if (QI (t5))
	{
		// time >= h.rvh_loaded_at + max(0, cvar_hget(cvarh_vr_revolver_spin_hold)))
		t9 = E (h)->rvh_loaded_at;
		t9 = t9 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_revolver_spin_hold));
		t9 = G->time >= t9;
	}
	if (t5 && t9)
	{
		// VR_Revolver_Eject(xHand, r, sprintf("a push of the hand (%.2f m/s over %.0f cm)", h.rvh_ejpeak, h.rvh_ejrun * 100), vr_rv_push);
		bi::sprintf (qstr::a_push_of_the_hand_2f, E (h)->rvh_ejpeak, E (h)->rvh_ejrun * 100.0f);
		qc::VR_Revolver_Eject (xHand, r, Str (Str (QI (F (OFS_RETURN)))), G->vr_rv_push);
		// h.rvh_ejrun = h.rvh_ejpeak = h.rvh_ejframes = 0;
		h.set (&qfields::rvh_ejframes, 0.0f);
		h.set (&qfields::rvh_ejpeak, 0.0f);
		h.set (&qfields::rvh_ejrun, 0.0f);
	}
	// VR_Revolver_OtherHand(xHand, h, r);
	qc::VR_Revolver_OtherHand (xHand, h, r);
	// };
}

// vr_revolver.qc:1108
void VR_Revolver_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_HandFrame);
	float t13 = F (83217); // (read before written on a path: the VM's slot)
	float w, reloads, ternary_77506, fr, hud, ternary_77509, ternary_77510, t4, t5, t8, t9, t10, t12, t14;
	int h, ternary, r, ternary_77504;
	glm::vec3 v3;
	// float w = VRGetWeapon(xHand);
	t5 = E (G->self)->weapon2 * (xHand == G->cVR_OffHand);
	w = (E (G->self)->weapon * (xHand != G->cVR_OffHand)) + t5;
	// entity h = xHand == cVR_OffHand ? self.vr_rv_h2 : self.vr_rv_h;
	if (xHand == G->cVR_OffHand)
	{
		ternary = E (G->self)->vr_rv_h2.ofs ();
	}
	else
	{
		ternary = E (G->self)->vr_rv_h.ofs ();
	}
	h = ternary;
	// entity r = w == WID_REVOLVER ? VRGetEntWeaponInst(self, xHand) : world;
	if (w == 31.0f)
	{
		t4 = qc::VRGetEntWeaponInst (G->self, xHand).bits ();
		ternary_77504 = QI (t4);
	}
	else
	{
		ternary_77504 = G->world.ofs ();
	}
	r = ternary_77504;
	// wpnstate (his VR note vrtesthall_2026-12-02_17-38-46: an embedded revolver opened, let go: "the cylinder will
	// automatically and suddenly reset to this closed position so it doesn't retain its state"): a revolver that leaves
	// the hand (let go where it is stuck, dropped, holstered, thrown) keeps its cylinder as it is. Its state is its
	// record's (.wi_rv*, docs/vr-port/WEAPON_STATE.md), never the hand's: this used to swing it home here.
	// if(h)
	if (h)
	{
		// h.rvh_inst = r;
		Ent (h).set (&qfields::rvh_inst, Ent (r));
	}
	// if(w != WID_REVOLVER || !r)
	if ((w != 31.0f) || QCPP_ENOT (r))
	{
		// if(h)
		if (h)
		{
			// h.rvh_rearm = FALSE;
			Ent (h).set (&qfields::rvh_rearm, 0.0f);
			// h.rvh_fire_at = 0;
			Ent (h).set (&qfields::rvh_fire_at, 0.0f);
			// h.rvh_smoke = 0;
			Ent (h).set (&qfields::rvh_smoke, 0.0f);
		}
		// if(xHand == cVR_OffHand) { self.vr_rv_hud2 = 0; } else { self.vr_rv_hud = 0; }
		if (xHand == G->cVR_OffHand)
		{
			game::self ().set (&qfields::vr_rv_hud2, 0.0f);
			// return;
			return;
		}
		// if(xHand == cVR_OffHand) { self.vr_rv_hud2 = 0; } else { self.vr_rv_hud = 0; }
		game::self ().set (&qfields::vr_rv_hud, 0.0f);
		// return;
		return;
	}
	// h = VR_Revolver_Hand(self, xHand);
	h = qc::VR_Revolver_Hand (G->self, xHand).ofs ();
	// h.rvh_inst = r;
	Ent (h).set (&qfields::rvh_inst, Ent (r));
	// if(!VRGetFireButtonPressed(xHand))
	t9 = E (G->self)->button3 * (xHand == G->cVR_OffHand);
	if (!QI ((E (G->self)->button0 * (xHand != G->cVR_OffHand)) + t9))
	{
		// h.rvh_rearm = FALSE;
		Ent (h).set (&qfields::rvh_rearm, 0.0f);
	}
	// float reloads = VRIsWeaponReloadingEnabledFor(self, xHand);
	reloads = qc::VRIsWeaponReloadingEnabledFor (game::self (), G->self, xHand);
	// VR_Revolver_Sync(r, reloads ? VRGetEntWeaponClip(self, xHand) : getCurrentAmmoCount(xHand));
	if (reloads != 0.0f)
	{
		t8 = qc::VRGetEntWeaponClip (G->self, xHand);
		ternary_77506 = t8;
	}
	else
	{
		ternary_77506 = qc::getCurrentAmmoCount (game::self (), xHand);
	}
	qc::VR_Revolver_Sync (Ent (r), ternary_77506);
	// if(h.rvh_fire_at > 0 && time >= h.rvh_fire_at)
	if (E (h)->rvh_fire_at > 0.0f && G->time >= E (h)->rvh_fire_at)
	{
		// VR_Revolver_Fall(xHand);
		qc::VR_Revolver_Fall (xHand);
	}
	// if(self.ishuman && self.health > 0 && VR_Reload_ManualInHand(self, xHand))
	t8 = E (G->self)->ishuman;
	t9 = t8 != 0.0f;
	if (QI (t9))
	{
		t9 = E (G->self)->health > 0.0f;
	}
	t8 = t8 && t9;
	if (QI (t8))
	{
		F (OFS_RETURN) = qc::VR_Reload_ManualInHand (G->self, xHand);
	}
	if (t8 && F (OFS_RETURN))
	{
		// if(!VR_FlatPlay(self))
		t8 = qc::VR_FlatPlay (G->self);
		if (!QI (t8))
		{
			// VR_Revolver_ReloadFrame(xHand, h, r);
			qc::VR_Revolver_ReloadFrame (xHand, Ent (h), Ent (r));
		}
		// else if(r.wi_rv_open && !VR_FlatReload_Busy(self, xHand) && self.vr_fprl_closeh != xHand + 1 &&
	}
	else
	{
		t8 = E (r)->wi_rv_open;
		t9 = t8 != 0.0f;
		if (QI (t9))
		{
			t9 = !qc::VR_FlatReload_Busy (G->self, xHand);
		}
		t8 = t8 && t9;
		if (QI (t8))
		{
			t9 = E (G->self)->vr_fprl_closeh != (xHand + 1.0f);
		}
		t8 = t8 && t9;
		if (QI (t8))
		{
			// !(VR_FlatReload_RevolverOpens(xHand) && VRGetEntWeaponClip(self, xHand) <= 0))
			t9 = qc::VR_FlatReload_RevolverOpens (game::self (), xHand);
			t10 = t9 != 0.0f;
			if (QI (t10))
			{
				t10 = qc::VRGetEntWeaponClip (G->self, xHand) <= 0.0f;
			}
			t9 = !(t9 && t10);
		}
		if (t8 && t9)
		{
			// VR_Revolver_Home(r);
			qc::VR_Revolver_Home (Ent (r));
		}
		// VR_Revolver_SpinStep(r);
	}
	qc::VR_Revolver_SpinStep (game::self (), Ent (r));
	// float fr = 0;
	fr = 0.0f;
	// if(h.rvh_fire_at > 0)
	if (E (h)->rvh_fire_at > 0.0f)
	{
		// fr = 1;
		fr = 1.0f;
		// else if(VRGetFireButtonPressed(xHand) && h.rvh_shot_at > 0 && time >= h.rvh_shot_at)
	}
	else
	{
		t13 = E (G->self)->button3 * (xHand == G->cVR_OffHand);
		t14 = (E (G->self)->button0 * (xHand != G->cVR_OffHand)) + t13;
		t12 = t14 != 0.0f;
		if (QI (t12))
		{
			t12 = E (h)->rvh_shot_at > 0.0f;
		}
		t12 = t14 && t12;
		if (QI (t12))
		{
			t13 = G->time >= E (h)->rvh_shot_at;
		}
		if (t12 && t13)
		{
			// fr = 2;
			fr = 2.0f;
		}
		// VRSetWeaponFrame(xHand, fr);
	}
	qc::VRSetWeaponFrame (game::self (), xHand, fr);
	// if(h.rvh_smoke > 0 && time >= h.rvh_smoke)
	t12 = E (h)->rvh_smoke > 0.0f;
	if (QI (t12))
	{
		t13 = G->time >= E (h)->rvh_smoke;
	}
	if (t12 && t13)
	{
		// if(cvar_hget(cvarh_vr_revolver_smoke) > 0)
		t12 = qbi::cvar_hget (G->cvarh_vr_revolver_smoke) > 0.0f;
		if (QI (t12))
		{
			// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_SMOKE, rint(3 * cvar_hget(cvarh_vr_revolver_smoke)));
			v3 = (E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
			     (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand));
			bi::particle2 (v3,
			               glm::vec3 (0.0f, 0.0f, 0.0f),
			               G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
			               qbi::rint (3.0f * qbi::cvar_hget (G->cvarh_vr_revolver_smoke)));
		}
		// h.rvh_smoke = 0;
		Ent (h).set (&qfields::rvh_smoke, 0.0f);
	}
	// float hud = r.wi_rv + (r.wi_rv_open ? 4096 : 0) + (time < h.rvh_rod ? 8192 : 0) + 16384 * r.wi_rv_at + 131072;
	t13 = E (r)->wi_rv;
	if (E (r)->wi_rv_open != 0.0f)
	{
		ternary_77509 = 4096.0f;
	}
	else
	{
		ternary_77509 = 0.0f;
	}
	t13 = t13 + ternary_77509;
	if (G->time < E (h)->rvh_rod)
	{
		ternary_77510 = 8192.0f;
	}
	else
	{
		ternary_77510 = 0.0f;
	}
	hud = ((t13 + ternary_77510) + (16384.0f * E (r)->wi_rv_at)) + 131072.0f;
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.vr_rv_hud2 = hud;
		game::self ().set (&qfields::vr_rv_hud2, hud);
		// self.vr_rv_cyl2 = VR_Revolver_CylAngle(r);
		F (OFS_RETURN) = qc::VR_Revolver_CylAngle (Ent (r));
		game::self ().set (&qfields::vr_rv_cyl2, F (OFS_RETURN));
		// };
		return;
	}
	// self.vr_rv_hud = hud;
	game::self ().set (&qfields::vr_rv_hud, hud);
	// self.vr_rv_cyl = VR_Revolver_CylAngle(r);
	F (OFS_RETURN) = qc::VR_Revolver_CylAngle (Ent (r));
	game::self ().set (&qfields::vr_rv_cyl, F (OFS_RETURN));
	// };
}

// vr_revolver.qc:1198
void VR_Revolver_PlayerFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Revolver_PlayerFrame);
	// VR_PropFire_With(cVR_MainHand, VR_Revolver_HandFrame);
	qc::VR_PropFire_With (G->TRUE_, G->VR_Revolver_HandFrame);
	// VR_PropFire_With(cVR_OffHand, VR_Revolver_HandFrame);
	qc::VR_PropFire_With (G->cVR_OffHand, G->VR_Revolver_HandFrame);
	// };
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
	// impl_weapon_item("progs/v_revolver.mdl", WID_REVOLVER);
	qc::impl_weapon_item (self, qstr::progs_v_revolver_mdl, 31.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Revolver_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_Precache ();
	QCPP_DONEG ();
}
void VR_Revolver_Chambers ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_Chambers ();
}
void VR_Revolver_CycleStep ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_CycleStep (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_RV_Wrap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RV_Wrap (F (OFS_PARM0));
}
void VR_RV_Pow4 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RV_Pow4 (F (OFS_PARM0));
}
void VR_Revolver_Chamber ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_Chamber (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Revolver_SetChamber ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_SetChamber (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Revolver_Count ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_Count (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Revolver_Desc ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Revolver_Desc (Ent (I (OFS_PARM0))).id ();
}
void VR_Revolver_Sync ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_Sync (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Revolver_CylAngle ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_CylAngle (Ent (I (OFS_PARM0)));
}
void VR_Revolver_Advance ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_Advance (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Revolver_Hand ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Revolver_Hand (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_RV_AngleNorm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RV_AngleNorm (F (OFS_PARM0));
}
void VR_Revolver_Frame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_Frame (game::self (), F (OFS_PARM0));
}
void VR_Revolver_ChamberFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_ChamberFor (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void VR_RV_Sound ()
{
	float* const qg = qcvm->globals;
	qc::VR_RV_Sound (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_Revolver_SlugBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_SlugBegin (game::self ());
	QCPP_DONEG ();
}
void VR_Revolver_SlugEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_SlugEnd ();
	QCPP_DONEG ();
}
void VR_Revolver_SlugFrom ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_SlugFrom (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void W_FireRevolver ()
{
	float* const qg = qcvm->globals;
	qc::W_FireRevolver (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Revolver_Fall ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_Fall (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Revolver_Attack ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_Attack (F (OFS_PARM0), F (OFS_PARM1), I (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Revolver_Open ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_Open (F (OFS_PARM0), Ent (I (OFS_PARM1)), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Revolver_IsOut ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_IsOut (Ent (I (OFS_PARM0)));
}
void VR_Revolver_Home ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_Home (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Revolver_Close ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_Close (F (OFS_PARM0), Ent (I (OFS_PARM1)), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Revolver_Eject ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_Eject (F (OFS_PARM0), Ent (I (OFS_PARM1)), Str (I (OFS_PARM2)), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Revolver_EjectReady ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_EjectReady (Ent (I (OFS_PARM0)));
}
void VR_Revolver_LoadInto ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_LoadInto (F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Revolver_FlickForce ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_FlickForce (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Revolver_FlickRate ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_FlickRate (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Revolver_ArmShare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_ArmShare (Ent (I (OFS_PARM0)));
}
void VR_Revolver_SwingGuard ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_SwingGuard (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Revolver_Flick ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_Flick (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Revolver_PushStep ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_PushStep (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_Revolver_Push ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Revolver_Push (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Revolver_OtherHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_OtherHand (F (OFS_PARM0), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Revolver_SpinStep ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_SpinStep (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Revolver_ReloadFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_ReloadFrame (F (OFS_PARM0), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Revolver_HandFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_HandFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Revolver_PlayerFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Revolver_PlayerFrame ();
	QCPP_DONEG ();
}
void weapon_revolver ()
{
	float* const qg = qcvm->globals;
	qc::weapon_revolver (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
