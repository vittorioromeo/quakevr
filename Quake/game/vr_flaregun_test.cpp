// vr_flaregun_test.cpp -- the game code of QuakeC's vr_flaregun_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_flaregun_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FLT_Check = 21682;
constexpr int VR_FLT_Next = 21683;
constexpr int VR_FLT_Trigger = 21684;
constexpr int VR_FLT_ClearFlares = 21685;
constexpr int VR_FLT_End = 21686;
constexpr int VR_FLT_Ahead = 21687;
constexpr int VR_FLT_FlareAt = 21688;
constexpr int VR_FLT_Give = 21689;
constexpr int VR_FLT_Scene = 21690;
constexpr int VR_FLC_List = 21691;
constexpr int VR_FLC_CrateUnder = 21692;
constexpr int VR_FLC_Tops = 21693;
constexpr int VR_FLC_Frame = 21694;
constexpr int VR_FLM_Frame = 21695;
constexpr int VR_FLT_Frame = 21696;
constexpr int VR_FlareGun_TestFrame = 21697;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_flaregun_test.qc:40
void VR_FLT_Check (float ok, Str what)
{
	QCPP_FN (VR_FLT_Check);
	int ternary, ternary_77502;
	qc::VR_Test_Count (ok);
	if (G->vr_flt_mode == 5.0f)
	{
		ternary = QS ("flaremuzzle").id ();
	}
	else
	{
		ternary = QS ("flaretest").id ();
	}
	if (ok != 0.0f)
	{
		ternary_77502 = QS ("PASS").id ();
	}
	else
	{
		ternary_77502 = QS ("FAIL").id ();
	}
	bi::dprint (bi::sprintf (QS ("%s: %s %s\n"), ternary, ternary_77502, what));
}

// vr_flaregun_test.qc:45
void VR_FLT_Next ()
{
	QCPP_FN (VR_FLT_Next);
	// void() VR_FLT_Next = { vr_flt_step++; vr_flt_frames = 0; };
	G->vr_flt_step = G->vr_flt_step + 1.0f;
	G->vr_flt_frames = 0.0f;
}

// vr_flaregun_test.qc:50
void VR_FLT_Trigger (float xOn)
{
	QCPP_FN (VR_FLT_Trigger);
	float ternary;
	int ternary_77501;
	if (xOn != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	xOn = ternary;
	if (xOn != G->vr_flt_trigger)
	{
		if (xOn != 0.0f)
		{
			ternary_77501 = QS ("+attack\n").id ();
		}
		else
		{
			ternary_77501 = QS ("-attack\n").id ();
		}
		bi::localcmd (Str (ternary_77501));
		G->vr_flt_trigger = xOn;
	}
}

// vr_flaregun_test.qc:61
void VR_FLT_ClearFlares ()
{
	QCPP_FN (VR_FLT_ClearFlares);
	int f = bi::find (G->world, fld::classname, QS ("vr_flare")).ofs ();
	while (frame.turn () && f)
	{
		int nx = bi::find (Ent (f), fld::classname, QS ("vr_flare")).ofs ();
		qc::sound (Ent (f), qk::CHAN_BODY, QS ("misc/null.wav"), 1.0f, qk::ATTN_IDLE);
		bi::remove (Ent (f));
		f = nx;
	}
}

// vr_flaregun_test.qc:73
void VR_FLT_End ()
{
	QCPP_FN (VR_FLT_End);
	qc::VR_FLT_Trigger (0.0f);
	qc::VR_FLT_ClearFlares ();
	qc::VR_NPT_Freeze (0.0f);
	bi::cvar_set (QS ("vr_weapon_grip_mode"), Str (QI (bi::ftos (G->vr_flt_grip).bits ())));
	bi::cvar_set (QS ("vr_flare_stick_time"), Str (QI (bi::ftos (G->vr_flt_stick).bits ())));
	bi::cvar_set (QS ("vr_flare_air_time"), Str (QI (bi::ftos (G->vr_flt_air).bits ())));
	bi::cvar_set (QS ("vr_flare_air_fall"), Str (QI (bi::ftos (G->vr_flt_fall).bits ())));
	bi::cvar_set (QS ("vr_agrunt_flaregun"), Str (QI (bi::ftos (G->vr_flt_agfg).bits ())));
	bi::cvar_set (QS ("vr_agrunt_dual_chance"), Str (QI (bi::ftos (G->vr_flt_dual).bits ())));
	if (!QI (G->vr_flt_notarget))
	{
		G->vr_flt_player.set (&qfields::flags,
		                      E (G->vr_flt_player)->flags - (float)((int)E (G->vr_flt_player)->flags & (int)qk::FL_NOTARGET));
	}
	qc::VR_Test_Verdict ();
	G->vr_flt_step = 0.0f;
}

// vr_flaregun_test.qc:90
glm::vec3 VR_FLT_Ahead (float xDist)
{
	QCPP_FN (VR_FLT_Ahead);
	float ternary;
	int p = G->vr_flt_player.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * xDist), 1.0f, Ent (p));
	if (G->trace_fraction < 1.0f)
	{
		ternary = 32.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	glm::vec3 at = G->trace_endpos - (G->v_forward * ternary);
	bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (p));
	return G->trace_endpos;
}

// vr_flaregun_test.qc:101
Ent VR_FLT_FlareAt (glm::vec3 xAt)
{
	QCPP_FN (VR_FLT_FlareAt);
	int f;
	{
		const SelfScope selfScope (G->vr_flt_player);
		glm::vec3 dir = qbi::normalize (xAt - E (G->vr_flt_player)->origin);
		dir.z = 0.0f;
		dir = qbi::normalize (dir);
		glm::vec3 v0 = xAt - (dir * 40.0f);
		f = qc::VR_Flare_Launch (game::self (), v0, dir, qbi::cvar_hget (G->cvarh_vr_flaregun_speed), glm::vec3 (0.0f, 0.0f, 0.0f))
		        .ofs ();
	}
	return Ent (f);
}

// vr_flaregun_test.qc:114
void VR_FLT_Give (float req)
{
	QCPP_FN (VR_FLT_Give);
	int p = G->vr_flt_player.ofs ();
	const SelfScope selfScope {Ent (p)};
	if ((req == 2.0f) || (req == 3.0f))
	{
		float t90 = qc::VR_FlareGun_Barrels ();
		qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, WID_FLAREGUN, 0.0f, t90);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		if (req == 3.0f)
		{
			float t91 = qc::VR_FlareGun_Barrels ();
			qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_FLAREGUN, 0.0f, t91);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
		}
		qc::updateAmmoCounters (game::self ());
		bi::dprint (bi::sprintf (QS ("flaretest: a flare gun in %s\n"),
		                         req == 3.0f ? QS ("both hands").id () : QS ("the main hand").id ()));
	}
	else
	{
		Ent (p).set (&qfields::holsterweapon3, WID_FLAREGUN);
		Ent (p).set (&qfields::holsterweaponflags3, 0.0f);
		Ent (p).set (&qfields::holsterweaponinst3, qc::WeaponInst_Carried (WID_FLAREGUN, qc::VR_FlareGun_Barrels (), 0.0f));
		Ent (p).set (&qfields::holsterweaponmodel3, qc::WeaponIdToModel (WID_FLAREGUN, 0.0f));
		Ent (p).set (&qfields::holsterweapon5, WID_FLAREGUN);
		Ent (p).set (&qfields::holsterweaponflags5, 0.0f);
		// (one fired: skin 1)
		Ent (p).set (&qfields::holsterweaponinst5, qc::WeaponInst_Carried (WID_FLAREGUN, 1.0f, 0.0f));
		Ent (p).set (&qfields::holsterweaponmodel5, qc::WeaponIdToModel (WID_FLAREGUN, 0.0f));
		bi::dprint (QS ("flaretest: a flare gun in the right hip (loaded) and the right upper holster (one fired)\n"));
	}
}

// vr_flaregun_test.qc:148
void VR_FLT_Scene ()
{
	QCPP_FN (VR_FLT_Scene);
	int p = G->vr_flt_player.ofs ();
	qc::VR_FLT_Give (2.0f);
	bi::cvar_set (QS ("vr_flare_stick_time"), QS ("600"));
	bi::cvar_set (QS ("vr_flare_air_time"), QS ("600"));
	bi::cvar_set (QS ("vr_flare_air_fall"), QS ("1"));
	{
		const SelfScope selfScope {Ent (p)};
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		glm::vec3 eye = E (p)->origin + glm::vec3 (0.0f, 0.0f, 22.0f);
		bi::traceline (eye, eye + (G->v_forward * 600.0f), 1.0f, Ent (p));
		// into the wall
		qc::VR_Flare_Launch (game::self (),
		                     G->trace_endpos - (G->v_forward * 24.0f),
		                     G->v_forward,
		                     600.0f,
		                     glm::vec3 (0.0f, 0.0f, 0.0f));
		// onto the floor
		qc::VR_Flare_Launch (game::self (),
		                     (E (p)->origin + (G->v_forward * 72.0f)) + glm::vec3 (0.0f, 0.0f, -10.0f),
		                     glm::vec3 (0.0f, 0.0f, -1.0f),
		                     200.0f,
		                     glm::vec3 (0.0f, 0.0f, 0.0f));
		glm::vec3 v0 = E (p)->origin + (G->v_forward * 160.0f);
		int a = qc::VR_Flare_Launch (game::self (),
		                             (v0 + (G->v_right * 48.0f)) + glm::vec3 (0.0f, 0.0f, 90.0f),
		                             glm::vec3 (0.0f, 0.0f, 1.0f),
		                             10.0f,
		                             glm::vec3 (0.0f, 0.0f, 0.0f))
		            .ofs ();
		// drifting above
		qc::VR_Flare_Drift (Ent (a));
	}
	bi::dprint (QS ("flaretest: the flares' scene: one into the wall ahead, one on the floor, one drifting\n"));
}

// vr_flaregun_test.qc:176
void VR_FLC_List (Str xWhen)
{
	QCPP_FN (VR_FLC_List);
	G->vr_flc_hash = 0.0f;
	G->vr_flc_far = 0.0f;
	G->vr_flc_n = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->weapon == WID_FLAREGUN)
		{
			G->vr_flc_n = G->vr_flc_n + 1.0f;
			float t0 = G->vr_flc_hash * 7.0f;
			t0 = t0 + qbi::fabs (qbi::rint (E (e)->origin.x));
			G->vr_flc_hash = qc::mod ((t0 + (qbi::fabs (qbi::rint (E (e)->origin.y)) * 3.0f)) +
			                              (qbi::fabs (qbi::rint (E (e)->origin.z)) * 5.0f),
			                          999983.0f);
			float near_ = 0.0f;
			RadiusList inRange (E (e)->origin, 64.0f);
			int c = inRange.next ();
			while (frame.turn () && c)
			{
				glm::vec3 d = E (c)->origin - E (e)->origin;
				d.z = 0.0f;
				t0 = qc::VR_Crate_Is (Ent (c));
				if (t0 && (t0 != 0.0f) && (E (c)->origin.z < E (e)->origin.z) && (qbi::vlen (d) < 48.0f))
				{
					near_ = 1.0f;
				}
				c = inRange.next ();
			}
			if (!QI (near_))
			{
				G->vr_flc_far = G->vr_flc_far + 1.0f;
			}
			bi::dprint (
			    bi::sprintf (QS ("flarecrates: %s: a flare gun at %v (on a crate: %g)\n"), xWhen, E (e)->origin, near_));
		}
		e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	bi::dprint (bi::sprintf (QS ("flarecrates: %s: %g flare guns, %g not on a crate, checksum %g\n"),
	                         xWhen,
	                         G->vr_flc_n,
	                         G->vr_flc_far,
	                         G->vr_flc_hash));
}

// vr_flaregun_test.qc:214
Ent VR_FLC_CrateUnder (Ent e)
{
	QCPP_FN (VR_FLC_CrateUnder);
	RadiusList inRange (E (e)->origin, 64.0f);
	int c = inRange.next ();
	while (frame.turn () && c)
	{
		glm::vec3 d = E (e)->origin - E (c)->origin;
		float t0 = qc::VR_Crate_Is (Ent (c));
		float t4 = (t0 != 0.0f) && (qbi::fabs (d.x) <= (E (c)->maxs.x + 1.0f));
		if (t0 && t4 && (qbi::fabs (d.y) <= (E (c)->maxs.y + 1.0f)) && (d.z >= (E (c)->maxs.z - 1.0f)) &&
		    (d.z <= (E (c)->maxs.z + 16.0f)))
		{
			return Ent (c);
		}
		c = inRange.next ();
	}
	return G->world;
}

// vr_flaregun_test.qc:229
void VR_FLC_Tops (float xSettled)
{
	QCPP_FN (VR_FLC_Tops);
	float t1 = F (77509); // (read before written on a path: the VM's slot)
	float t0;
	float i = 0.0f;
	float guns = 0.0f;
	float bars = 0.0f;
	float barrelGuns = 0.0f;
	float off = 0.0f;
	float moved = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && QF (e) && (i < qk::VR_FLC_ITEMS))
	{
		// if(e.weapon == WID_FLAREGUN || e.weapon == WID_CROWBAR)
		t0 = E (e)->weapon == WID_FLAREGUN;
		if (!QI (t0))
		{
			t1 = E (e)->weapon == 17.0f;
		}
		if (t0 || t1)
		{
			int c = qc::VR_FLC_CrateUnder (Ent (e)).ofs ();
			t0 = E (e)->weapon == WID_CROWBAR;
			if (QI (t0))
			{
				bars = bars + 1.0f;
			}
			else
			{
				guns = guns + 1.0f;
				if (c)
				{
					t0 = bi::strstrofs (E (c)->model, QS ("barrel"), 0.0f) >= 0.0f;
				}
				if (QF (c) && t0)
				{
					barrelGuns = barrelGuns + 1.0f;
				}
			}
			if (!c)
			{
				off = off + 1.0f;
				bi::dprint (bi::sprintf (QS ("flaretops: weapon %g at %v on no top\n"), E (e)->weapon, E (e)->origin));
			}
			if (!QI (xSettled))
			{
				game::ref (G->vr_flc_x, i) = E (e)->origin.x;
				game::ref (G->vr_flc_y, i) = E (e)->origin.y;
				game::ref (G->vr_flc_z, i) = E (e)->origin.z;
			}
			else
			{
				t0 = E (e)->origin.x;
				t0 = qbi::fabs (t0 - game::at (G->vr_flc_x, i)) > 2.0f;
				if (!QI (t0))
				{
					t1 = E (e)->origin.y;
					t1 = qbi::fabs (t1 - game::at (G->vr_flc_y, i)) > 2.0f;
				}
				t0 = t0 || t1;
				if (!QI (t0))
				{
					t1 = E (e)->origin.z;
					t1 = qbi::fabs (t1 - game::at (G->vr_flc_z, i)) > 2.0f;
				}
				if (t0 || t1)
				{
					moved = moved + 1.0f;
					t0 = game::at (G->vr_flc_x, i);
					t1 = game::at (G->vr_flc_y, i);
					F (OFS_RETURN) = game::at (G->vr_flc_z, i);
					bi::dprint (bi::sprintf (QS ("flaretops: weapon %g moved from %g %g %g to %v\n"),
					                         E (e)->weapon,
					                         t0,
					                         t1,
					                         F (OFS_RETURN),
					                         E (e)->origin));
				}
			}
			i = i + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	if (!QI (xSettled))
	{
		bi::dprint (bi::sprintf (QS ("flaretops: laid %g flare guns (%g on barrels), %g crowbars, %g on no top\n"),
		                         guns,
		                         barrelGuns,
		                         bars,
		                         off));
		return;
	}
	qc::VR_Test_Begin (QS ("flaretops"));
	t0 = (guns > 0.0f) && (bars > 0.0f);
	bi::sprintf (QS ("settled: %g flare guns, %g crowbars"), guns, bars);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = barrelGuns > 0.0f;
	bi::sprintf (QS ("%g flare guns on barrels"), barrelGuns);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = !off;
	bi::sprintf (QS ("%g on no top"), off);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = !moved;
	bi::sprintf (QS ("%g moved"), moved);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
}

// vr_flaregun_test.qc:283
void VR_FLC_Frame ()
{
	QCPP_FN (VR_FLC_Frame);
	int ternary, ternary_77503;
	G->vr_flc_frames = G->vr_flc_frames + 1.0f;
	float req = qbi::cvar_hget (G->cvarh_vr_flare_test);
	if (req == 10.0f)
	{
		if (G->vr_flc_frames == 3.0f)
		{
			qc::VR_FLC_Tops (0.0f);
		}
		// if(vr_flc_frames == 3 + VR_FLC_SETTLE_FRAMES)
		if (G->vr_flc_frames == 219.0f)
		{
			qc::VR_FLC_Tops (1.0f);
			bi::cvar_set (QS ("vr_flare_test"), QS ("0"));
		}
		return;
	}
	if (G->vr_flc_listed || (G->time < 2.0f))
	{
		return;
	}
	G->vr_flc_listed = 1.0f;
	if (req == 7.0f)
	{
		qc::VR_FLC_List (QS ("first plan"));
		bi::cvar_set (QS ("temp1"), Str (QI (bi::ftos (G->vr_flc_hash).bits ())));
		bi::cvar_set (QS ("vr_flare_test"), QS ("8"));
		bi::localcmd (QS ("restart\n"));
		return;
	}
	float first = qbi::cvar_hget (G->cvarh_temp1);
	qc::VR_FLC_List (QS ("planned again"));
	float ok = (first == G->vr_flc_hash) && (G->vr_flc_n > 0.0f) && (G->vr_flc_far == 0.0f);
	if (ok != 0.0f)
	{
		ternary = QS ("PASS").id ();
	}
	else
	{
		ternary = QS ("FAIL").id ();
	}
	if (first == G->vr_flc_hash)
	{
		ternary_77503 = QS ("the same plan").id ();
	}
	else
	{
		ternary_77503 = QS ("a different plan").id ();
	}
	bi::dprint (bi::sprintf (QS ("flarecrates: %s: %s (%g, %g), %g on crates, %g not\n"),
	                         ternary,
	                         ternary_77503,
	                         first,
	                         G->vr_flc_hash,
	                         G->vr_flc_n,
	                         G->vr_flc_far));
	bi::cvar_set (QS ("vr_flare_test"), QS ("0"));
}

// vr_flaregun_test.qc:324
void VR_FLM_Frame (Ent self)
{
	QCPP_FN (VR_FLM_Frame);
	float t0;
	int p = G->vr_flt_player.ofs ();
	float s = G->vr_flt_step;
	if ((s == 1.0f) && (G->vr_flt_frames == 1.0f))
	{
		bi::localcmd (QS ("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"));
		return;
	}
	if ((s == 1.0f) && (G->vr_flt_frames >= 12.0f) && (G->time >= E (p)->vr_readytime))
	{
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_FLAREGUN, 0.0f, qc::VR_FlareGun_Barrels ());
		qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
		qc::VRSetAttackFinished (self, qk::cVR_MainHand, 0.0f);
		G->vr_fg_shots = 0.0f;
		qc::VR_FLT_Next ();
		return;
	}
	if (s == 2.0f)
	{
		qc::VR_FLT_Trigger (float (((G->vr_flt_frames >= 2.0f) && (G->vr_flt_frames <= 6.0f)) ||
		                           ((G->vr_flt_frames >= 40.0f) && (G->vr_flt_frames <= 44.0f))));
		if ((G->vr_fg_shots == 1.0f) && (G->vr_flt_barrel0 < 0.0f))
		{
			G->vr_flt_barrel0 = G->vr_fg_lastbarrel;
			G->vr_flt_from0 = G->vr_fg_lastfrom;
			bi::makevectors (qc::VRGetWeaponFireRot (self, qk::cVR_MainHand));
			G->vr_flt_fwd0 = G->v_forward;
			G->vr_flt_up0 = G->v_up;
			// vector m = VRGetMuzzlePos(cVR_MainHand);
			glm::vec3 m = (self->muzzlepos * 1.0f) + (self->offmuzzlepos * 0.0f);
			t0 = G->vr_flt_barrel0 == 0.0f && qbi::vlen (G->vr_flt_from0 - m) < 0.0500000007f;
			F (OFS_RETURN) = qbi::vlen (G->vr_flt_from0 - m);
			bi::sprintf (QS ("the first flare from the top barrel's muzzle: barrel %g, %.3f units from the muzzle"),
			             G->vr_flt_barrel0,
			             F (OFS_RETURN));
			qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
			float off = qc::VR_DegreesBetween (E (G->vr_fg_lastflare)->velocity, G->vr_flt_fwd0);
			t0 = off < 0.5f;
			bi::sprintf (QS ("the first flare along the shot line: %.3f degrees off"), off);
			qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if ((G->vr_fg_shots == 2.0f) && (G->vr_flt_barrel1 < 0.0f))
		{
			G->vr_flt_barrel1 = G->vr_fg_lastbarrel;
			G->vr_flt_from1 = G->vr_fg_lastfrom;
			glm::vec3 d = G->vr_flt_from0 - G->vr_flt_from1;
			bi::weaponvalue (QS ("progs/v_flaregun.mdl"), QS ("scale"));
			float want = qk::VR_FLAREGUN_BARREL_GAP * F (OFS_RETURN);
			float along = qdot (d, G->vr_flt_up0);
			float across = qbi::vlen (d - (G->vr_flt_up0 * along));
			t0 = G->vr_flt_barrel1 == 1.0f && qbi::fabs (along - want) < 0.0500000007f && (across < 0.0500000007f);
			bi::sprintf (QS ("the second from the bottom barrel's: barrel %g, %.3f units under the first along the gun's up (want %.3f), %.3f off it"),
			             G->vr_flt_barrel1,
			             along,
			             want,
			             across);
			qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
			QSETV (OFS_RETURN, qc::VRGetWeaponFireRotFwd (self, qk::cVR_MainHand));
			float off1 = qc::VR_DegreesBetween (E (G->vr_fg_lastflare)->velocity, QV (OFS_RETURN));
			t0 = off1 < 0.5f;
			bi::sprintf (QS ("the second along the shot line: %.3f degrees off"), off1);
			qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_flt_frames == 60.0f)
		{
			t0 = G->vr_fg_shots == 2.0f;
			bi::sprintf (QS ("two flares fired (%g)"), G->vr_fg_shots);
			qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_FLT_End ();
		}
	}
}

// vr_flaregun_test.qc:381
void VR_FLT_Frame ()
{
	QCPP_FN (VR_FLT_Frame);
	float t1 = F (77562); // (read before written on a path: the VM's slot)
	float t2 = F (87829); // (read before written on a path: the VM's slot)
	float s, best, k, lasted, room, sp, sank, lasted7, ternary_77534, main_, n0, n1, n2, sk1, sk2, draws, dead, t0;
	int p, w, w1, g_, os3, c, os4, b, f, a, pooled, ternary, ternary_77533, ag, ternary_77537, ternary_77538, os8, fl,
	    thrown, tw, ternary_77549, cg, lf, cg2;
	glm::vec3 at3, at4, to, dir4, mid, v0;
	p = G->vr_flt_player.ofs ();
	s = G->vr_flt_step;
	t0 = s == 1.0f;
	if (QI (t0))
	{
		t1 = G->time < E (p)->vr_readytime;
	}
	if (t0 && t1)
	{
		// (the player not ready yet after spawning: its guns don't fire)
		G->vr_flt_frames = 0.0f;
	}
	else if ((s == 1.0f) && (G->vr_flt_frames == 1.0f))
	{
		// (the main hand out ahead, aiming level)
		bi::localcmd (QS ("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"));
	}
	else
	{
		t1 = G->vr_flt_frames >= 12.0f;
		if ((s == 1.0f) && t1)
		{
			t1 = QF (QCPP_ADDRESS (p, fld::flags, 775938));
			QCPP_STOREP (QI (t1), QI ((float)((int)E (p)->flags | (int)qk::FL_GODMODE)));
			F (OFS_RETURN) = qc::VR_FlareGun_Barrels ();
			qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_FLAREGUN, 0.0f, F (OFS_RETURN));
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
			qc::updateAmmoCounters (game::self ());
			qc::VRSetAttackFinished (game::self (), qk::cVR_MainHand, 0.0f);
			G->vr_fg_dry = 0.0f;
			G->vr_fg_shots = 0.0f;
			t0 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 2.0f;
			if (QI (t0))
			{
				t1 = E (p)->ammocounter == 2.0f;
			}
			t0 = (t0 && t1) && qc::VR_FlareGun_Skin (2.0f) == 0.0f;
			F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
			t1 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::VR_FlareGun_Skin (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand));
			bi::sprintf (QS ("loaded: clip %g, its counter %g, skin %g"), t1, E (p)->ammocounter, F (OFS_RETURN));
			qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_FLT_Next ();
		}
		else if (s == 2.0f)
		{
			t1 = G->vr_flt_frames <= 32.0f;
			t0 = (G->vr_flt_frames >= 2.0f) && t1;
			if (!QI (t0))
			{
				t1 = (G->vr_flt_frames >= 40.0f) && (G->vr_flt_frames <= 44.0f);
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = (G->vr_flt_frames >= 80.0f) && (G->vr_flt_frames <= 84.0f);
			}
			qc::VR_FLT_Trigger (float (t0 || t1));
			if ((G->vr_fg_shots == 1.0f) && (G->vr_flt_barrel0 < 0.0f))
			{
				G->vr_flt_barrel0 = G->vr_fg_lastbarrel;
			}
			if ((G->vr_fg_shots == 2.0f) && (G->vr_flt_barrel1 < 0.0f))
			{
				G->vr_flt_barrel1 = G->vr_fg_lastbarrel;
			}
			if (G->vr_flt_frames == 34.0f)
			{
				t1 = G->vr_flt_barrel0 == 0.0f;
				t0 = (G->vr_fg_shots == 1.0f) && t1;
				if (QI (t0))
				{
					t1 = qc::VR_FlareGun_Skin (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand)) == 1.0f;
				}
				t0 = t0 && t1;
				F (OFS_RETURN) = qc::VR_FlareGun_Skin (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand));
				bi::sprintf (QS ("the trigger held 0.4 s: %g flare (want 1), from barrel %g (the top: 0), skin %g (want 1)"),
				             G->vr_fg_shots,
				             G->vr_flt_barrel0,
				             F (OFS_RETURN));
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			if (G->vr_flt_frames == 110.0f)
			{
				t0 = (G->vr_fg_shots == 2.0f) && (G->vr_flt_barrel1 == 1.0f);
				t1 = G->vr_fg_dry == 1.0f;
				t0 = t0 && t1;
				bi::sprintf (QS ("pulled again: %g flares (want 2), the second from barrel %g (the bottom: 1); a third pull: %g dry clicks (want 1)"),
				             G->vr_fg_shots,
				             G->vr_flt_barrel1,
				             G->vr_fg_dry);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				t0 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 0.0f;
				if (QI (t0))
				{
					t1 = E (p)->ammocounter == 0.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = qc::VR_FlareGun_Skin (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand)) == 2.0f;
				}
				t0 = t0 && t1;
				F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
				t1 = F (OFS_RETURN);
				F (OFS_RETURN) = qc::VR_FlareGun_Skin (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand));
				bi::sprintf (QS ("spent: clip %g, counter %g, skin %g (want 2)"), t1, E (p)->ammocounter, F (OFS_RETURN));
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				w = qc::VR_FlareGun_Spawn (G->world,
				                           E (p)->origin + glm::vec3 (0.0f, 0.0f, 48.0f),
				                           glm::vec3 (0.0f, 0.0f, 0.0f),
				                           glm::vec3 (0.0f, 0.0f, 0.0f),
				                           0.0f)
				        .ofs ();
				t0 = QF (w) && E (w)->vr_depleted;
				if (QI (t0))
				{
					t1 = E (w)->skin == 2.0f;
				}
				t0 = (t0 && t1) && qc::VR_EnemyGun_DepletedSkipped (Ent (w));
				F (OFS_RETURN) = qc::VR_EnemyGun_DepletedSkipped (Ent (w));
				bi::sprintf (QS ("a spent one lying about: depleted %g (no loot beam, no force grab: %g), skin %g"),
				             E (w)->vr_depleted,
				             F (OFS_RETURN),
				             E (w)->skin);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				w1 = qc::VR_FlareGun_Spawn (G->world,
				                            E (p)->origin + glm::vec3 (0.0f, 0.0f, 48.0f),
				                            glm::vec3 (0.0f, 0.0f, 0.0f),
				                            glm::vec3 (0.0f, 0.0f, 0.0f),
				                            1.0f)
				         .ofs ();
				if (w1)
				{
					t0 = !E (w1)->vr_depleted;
				}
				t0 = QF (w1) && t0;
				if (QI (t0))
				{
					t1 = E (w1)->skin == 1.0f;
				}
				t0 = t0 && t1;
				bi::sprintf (QS ("one with a flare left: depleted %g, skin %g"), E (w1)->vr_depleted, E (w1)->skin);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				if (w)
				{
					bi::remove (Ent (w));
				}
				if (w1)
				{
					bi::remove (Ent (w1));
				}
				qc::VR_FLT_ClearFlares ();
				// (a grunt, its fists: standing still)
				G->vr_flt_e = qc::VR_NPT_Grunt (140.0f, -1.0f, 0.0f);
				G->vr_flt_t0 = 0.0f;
				G->vr_fg_ignited = 0.0f;
				G->vr_fg_hits = 0.0f;
				qc::VR_FLT_Next ();
			}
		}
		else if (s == 3.0f)
		{
			g_ = G->vr_flt_e.ofs ();
			// (its own start done: it takes damage)
			if ((G->vr_flt_t0 == 0.0f) && E (g_)->takedamage)
			{
				qc::VR_FLT_FlareAt (E (g_)->origin + glm::vec3 (0.0f, 0.0f, 8.0f));
				bi::dprint (bi::sprintf (QS ("flaretest: a flare at the grunt at %v (you at %v), %g frames in\n"),
				                         E (g_)->origin,
				                         E (p)->origin,
				                         G->vr_flt_frames));
				G->vr_flt_t0 = G->time;
			}
			t1 = G->vr_flt_frames == 90.0f;
			if ((G->vr_fg_hits >= 1.0f) || t1)
			{
				t0 = G->vr_fg_hits == 1.0f;
				if (QI (t0))
				{
					t1 = E (g_)->burn_fire != G->world;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (g_)->health < 30.0f;
				}
				t0 = t0 && t1;
				t0 = t0 && (G->vr_fg_ignited == 1.0f);
				bi::sprintf (QS ("a grunt struck (%g hits): health %g of 30, on fire %g"),
				             G->vr_fg_hits,
				             E (g_)->health,
				             float (E (g_)->burn_fire != G->world));
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				if (E (g_)->burn_fire)
				{
					bi::remove (E (g_)->burn_fire);
					Ent (g_).set (&qfields::burn_fire, G->world);
				}
				qc::VR_AGT_Remove (Ent (g_));
				qc::VR_FLT_ClearFlares ();
				at3 = qc::VR_FLT_Ahead (140.0f);
				os3 = G->self.ofs ();
				G->self = Ent (bi::spawn ().ofs ());
				bi::setorigin (G->self, at3 + glm::vec3 (0.0f, 0.0f, 40.0f));
				qc::vr_crate ();
				G->vr_flt_e = G->self;
				G->self = Ent (os3);
				G->vr_fg_ignited = 0.0f;
				G->vr_fg_hits = 0.0f;
				qc::VR_FLT_Next ();
			}
		}
		else if (s == 4.0f)
		{
			c = G->vr_flt_e.ofs ();
			if (G->vr_flt_frames == 3.0f)
			{
				qc::VR_FLT_FlareAt (E (c)->origin + ((E (c)->mins + E (c)->maxs) * 0.5f));
			}
			t1 = G->vr_flt_frames == 72.0f;
			if ((G->vr_fg_hits >= 1.0f) || t1)
			{
				t0 = G->vr_fg_hits == 1.0f;
				if (QI (t0))
				{
					t1 = E (c)->burn_fire != G->world;
				}
				t0 = t0 && t1;
				bi::sprintf (QS ("a crate struck (%g hits): on fire %g"), G->vr_fg_hits, float (E (c)->burn_fire != G->world));
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				if (E (c)->burn_fire)
				{
					bi::remove (E (c)->burn_fire);
					Ent (c).set (&qfields::burn_fire, G->world);
				}
				bi::remove (Ent (c));
				qc::VR_FLT_ClearFlares ();
				at4 = qc::VR_FLT_Ahead (160.0f);
				os4 = G->self.ofs ();
				G->self = Ent (bi::spawn ().ofs ());
				bi::setorigin (G->self, at4 + glm::vec3 (0.0f, 0.0f, 8.0f));
				qc::misc_explobox (game::self ());
				G->vr_flt_e = G->self;
				G->self = Ent (os4);
				G->vr_fg_booms = 0.0f;
				G->vr_fg_hits = 0.0f;
				qc::VR_FLT_Next ();
			}
		}
		else if (s == 5.0f)
		{
			b = G->vr_flt_e.ofs ();
			if (G->vr_flt_frames == 3.0f)
			{
				qc::VR_FLT_FlareAt (E (b)->origin + ((E (b)->mins + E (b)->maxs) * 0.5f));
			}
			if ((G->vr_fg_hits >= 1.0f) || (G->vr_flt_frames == 72.0f))
			{
				t1 = G->vr_fg_booms == 1.0f;
				t0 = (G->vr_fg_hits == 1.0f) && t1;
				if (QI (t0))
				{
					t1 = QCPP_SEQ (E (b)->classname, QS ("explo_box"));
					if (!QI (t1))
					{
						t2 = E (b)->health <= 0.0f;
					}
					t1 = t1 || t2;
				}
				t0 = t0 && t1;
				bi::sprintf (QS ("an explosive box struck (%g hits): set off %g (%s, health %g)"),
				             G->vr_fg_hits,
				             G->vr_fg_booms,
				             E (b)->classname.bits (),
				             E (b)->health);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				qc::VR_FLT_ClearFlares ();
				bi::cvar_set (QS ("vr_flare_stick_time"), QS ("2"));
				best = 100000.0f;
				to = glm::vec3 (0.0f, 0.0f, 0.0f);
				dir4 = glm::vec3 (0.0f, 0.0f, 0.0f);
				k = 0.0f;
				for (;;)
				{
					frame.loop ();
					if (!(k < 4.0f))
						break;
					t1 = k * 90.0f;
					bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + t1));
					bi::traceline (E (p)->origin + glm::vec3 (0.0f, 0.0f, 20.0f),
					               (E (p)->origin + glm::vec3 (0.0f, 0.0f, 20.0f)) + (G->v_forward * 2000.0f),
					               1.0f,
					               Ent (p));
					t0 = G->trace_fraction < 1.0f;
					if (QI (t0))
					{
						t1 = (G->trace_fraction * 2000.0f) < best;
					}
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = (G->trace_fraction * 2000.0f) > 48.0f;
					}
					if (t0 && t1)
					{
						best = G->trace_fraction * 2000.0f;
						to = G->trace_endpos;
						dir4 = G->v_forward;
					}
					k = k + 1.0f;
				}
				{
					const SelfScope selfScope {Ent (p)};
					v0 = to - (dir4 * 40.0f);
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flaregun_speed);
					G->vr_flt_e = qc::VR_Flare_Launch (game::self (), v0, dir4, F (OFS_RETURN), glm::vec3 (0.0f, 0.0f, 0.0f));
				}
				G->vr_flt_t0 = 0.0f;
				bi::dprint (bi::sprintf (QS ("flaretest: a flare at the wall %.0f units away\n"), best));
				qc::VR_FLT_Next ();
			}
		}
		else
		{
			if (s == 6.0f)
			{
				f = G->vr_flt_e.ofs ();
				t0 = (G->vr_flt_t0 == 0.0f) && QF (f);
				if (QI (t0))
				{
					t1 = QCPP_SEQ (E (f)->classname, QS ("vr_flare"));
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (f)->vr_flare_state == qk::VR_FLARE_STUCK;
				}
				if (t0 && t1)
				{
					G->vr_flt_t0 = G->time;
					t0 = E (f)->skin == 1.0f;
					if (QI (t0))
					{
						t1 = E (f)->movetype == qk::MOVETYPE_NONE;
					}
					t0 = (t0 && t1) && qveq (E (f)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
					bi::sprintf (QS ("stuck in the wall: skin %g, still %g"),
					             E (f)->skin,
					             float (E (f)->movetype == qk::MOVETYPE_NONE));
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				t1 = G->vr_fg_out.ofs () != f;
				t0 = (G->vr_flt_t0 > 0.0f) && t1;
				if (QI (t0))
				{
					t1 = (G->time - G->vr_flt_t0) > 1.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = (G->time - G->vr_flt_t0) < 1.01999998f;
				}
				if (t0 && t1)
				{
					t0 = E (f)->alpha < 1.0f;
					if (QI (t0))
					{
						t1 = E (f)->alpha > 0.5f;
					}
					t0 = t0 && t1;
					bi::sprintf (QS ("burning out over its last 1.5 s: alpha %.2f at 1.0 s"), E (f)->alpha);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				t0 = G->vr_flt_t0 > 0.0f;
				if (QI (t0))
				{
					t1 = G->vr_fg_out.ofs () == f;
					if (!QI (t1))
					{
						t2 = E (f)->vr_flare_state != qk::VR_FLARE_STUCK;
					}
					t1 = t1 || t2;
				}
				if (t0 && t1)
				{
					lasted = G->vr_fg_out_at - G->vr_flt_t0;
					t0 = qbi::fabs (lasted - 2.0f) < 0.0799999982f;
					bi::sprintf (QS ("out after %.2f s stuck (vr_flare_stick_time 2)"), lasted);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
					bi::traceline (E (p)->origin, E (p)->origin + glm::vec3 (0.0f, 0.0f, 400.0f), 1.0f, Ent (p));
					room = qbi::vlen (G->trace_endpos - E (p)->origin);
					t0 = 2.0f * qbi::cvar_hget (G->cvarh_vr_flaregun_gravity);
					t0 = t0 * qbi::cvar_hget (G->cvarh_sv_gravity);
					sp = qbi::sqrt (t0 * qbi::min_ (100.0f, room * 0.400000006f));
					bi::cvar_set (QS ("vr_flare_air_time"), QS ("3"));
					bi::cvar_set (QS ("vr_flare_air_fall"), QS ("20"));
					{
						const SelfScope selfScope2 {Ent (p)};
						bi::makevectors (glm::vec3 (-89.0f, 0.0f, 0.0f) + (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y));
						G->vr_flt_e = qc::VR_Flare_Launch (game::self (),
						                                   E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f),
						                                   G->v_forward,
						                                   sp / G->v_forward.z,
						                                   glm::vec3 (0.0f, 0.0f, 0.0f));
					}
					G->vr_flt_t0 = 0.0f;
					bi::dprint (
					    bi::sprintf (QS ("flaretest: a flare up at %.0f u/s (headroom %.0f)\n"), sp / G->v_forward.z, room));
					qc::VR_FLT_Next ();
					goto s777039;
				}
				if (!(G->vr_flt_frames == 432.0f))
					goto s777039;
				qc::VR_FLT_Check (0.0f, QS ("the wall's flare: never stuck or never out"));
				qc::VR_FLT_End ();
				return;
			}
			if (s == 7.0f)
			{
				a = G->vr_flt_e.ofs ();
				t0 = G->vr_flt_t0 == 0.0f;
				if (QI (t0))
				{
					t1 = QCPP_SEQ (E (a)->classname, QS ("vr_flare"));
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (a)->vr_flare_state == qk::VR_FLARE_AIR;
				}
				if (t0 && t1)
				{
					G->vr_flt_t0 = G->time;
					G->vr_flt_z0 = E (a)->origin.z;
					t0 = E (a)->skin == 2.0f && E (a)->movetype == qk::MOVETYPE_FLY;
					bi::sprintf (QS ("at the top of its climb, drifting: skin %g"), E (a)->skin);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				t1 = G->vr_fg_out.ofs () != a;
				t0 = (G->vr_flt_t0 > 0.0f) && t1;
				if (QI (t0))
				{
					t1 = (G->time - G->vr_flt_t0) >= 1.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = (G->time - G->vr_flt_t0) < 1.01199996f;
				}
				if (t0 && t1)
				{
					sank = G->vr_flt_z0 - E (a)->origin.z;
					t0 = qbi::fabs (sank - 20.0f) < 2.0f;
					bi::sprintf (QS ("sinking: %.1f units in its first second (want 20)"), sank);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				t0 = G->vr_flt_t0 > 0.0f;
				if (QI (t0))
				{
					t1 = G->vr_fg_out.ofs () == a;
					if (!QI (t1))
					{
						t2 = E (a)->vr_flare_state != qk::VR_FLARE_AIR;
					}
					t1 = t1 || t2;
				}
				if (t0 && t1)
				{
					lasted7 = G->vr_fg_out_at - G->vr_flt_t0;
					t0 = qbi::fabs (lasted7 - 3.0f) < 0.0799999982f;
					t0 = t0 && (G->vr_fg_out.ofs () == a);
					t1 = G->vr_fg_out.ofs () != a;
					bi::sprintf (QS ("out after %.2f s drifting (vr_flare_air_time 3; landed first: %g)"), lasted7, t1);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
					qc::VR_FLT_ClearFlares ();
					bi::cvar_set (QS ("vr_agrunt_flaregun"), QS ("1"));
					bi::cvar_set (QS ("vr_agrunt_dual_chance"), QS ("0"));
					pooled = qc::VR_NPT_Grunt (200.0f, 0.0f, 0.0f).ofs ();
					if (E (pooled)->vr_ag_prop)
					{
						t0 = E (E (pooled)->vr_ag_prop)->weapon == WID_FLAREGUN;
						if (QI (t0))
						{
							t1 = E (pooled)->vr_ag_main_wid > 0.0f;
						}
						ternary = QI (t0 && t1);
					}
					else
					{
						ternary = QI (E (pooled)->vr_ag_main_wid == 0.0f);
					}
					if (E (pooled)->vr_ag_prop)
					{
						ternary_77533 = E (E (pooled)->vr_ag_prop)->netname.id ();
					}
					else
					{
						ternary_77533 = QS ("fists").id ();
					}
					I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (pooled)->vr_ag_main_wid).id ();
					bi::sprintf (QS ("one from the pool: %s first, its %s stowed"), ternary_77533, F (OFS_RETURN));
					qc::VR_FLT_Check (QF (ternary), Str (QI (F (OFS_RETURN))));
					qc::VR_AGT_Remove (Ent (pooled));
					// vr_flt_e = VR_NPT_Grunt(300, cvar_hget(cvarh_temp1) > 0 ? cvar_hget(cvarh_temp1) : WID_SHOTGUN, 0);
					t0 = qbi::cvar_hget (G->cvarh_temp1) > 0.0f;
					if (QI (t0))
					{
						t0 = qbi::cvar_hget (G->cvarh_temp1);
						ternary_77534 = t0;
					}
					else
					{
						ternary_77534 = 4.0f;
					}
					G->vr_flt_e = qc::VR_NPT_Grunt (300.0f, ternary_77534, 0.0f);
					qc::VR_AG_MaybeFlareGun (G->vr_flt_e, 0.0f);
					qc::VR_FLT_Next ();
					goto s777039;
				}
				if (!(G->vr_flt_frames == 576.0f))
					goto s777039;
				bi::sprintf (QS ("the air flare: never drifted or never out (state %g)"), E (a)->vr_flare_state);
				qc::VR_FLT_Check (0.0f, Str (QI (F (OFS_RETURN))));
				qc::VR_FLT_End ();
				return;
			}
			t1 = G->vr_flt_frames == 2.0f;
			if ((s == 8.0f) && t1)
			{
				ag = G->vr_flt_e.ofs ();
				main_ = E (ag)->vr_ag_main_wid;
				// VR_FLT_Check(ag.vr_ag_prop && ag.vr_ag_prop.weapon == WID_FLAREGUN && main > 0 && ag.vr_ag_prop.skin == 0,
				t0 = E (ag)->vr_ag_prop.bits ();
				if (QI (t0))
				{
					t1 = E (E (ag)->vr_ag_prop)->weapon == 30.0f;
				}
				t0 = t0 && t1;
				t1 = main_ > 0.0f;
				t0 = (t0 && t1) && E (E (ag)->vr_ag_prop)->skin == 0.0f;
				if (E (ag)->vr_ag_prop)
				{
					ternary_77537 = E (E (ag)->vr_ag_prop)->netname.id ();
				}
				else
				{
					ternary_77537 = QS ("none").id ();
				}
				t1 = main_ > 0.0f;
				if (QI (t1))
				{
					t1 = qc::WeaponIdToWeaponName (main_).bits ();
					ternary_77538 = QI (t1);
				}
				else
				{
					ternary_77538 = QS ("nothing").id ();
				}
				bi::sprintf (QS ("an armed grunt with a flare gun first (%s), its %s stowed"), ternary_77537, ternary_77538);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				os8 = G->self.ofs ();
				G->self = Ent (ag);
				Ent (ag).set (&qfields::enemy, Ent (p));
				n0 = 0.0f;
				n1 = 0.0f;
				n2 = 0.0f;
				sk1 = -1.0f;
				sk2 = -1.0f;
				fl = bi::find (G->world, fld::classname, QS ("vr_flare")).ofs ();
				for (;;)
				{
					frame.loop ();
					if (!fl)
						break;
					if (E (fl)->owner.ofs () == ag)
					{
						n0 = n0 + 1.0f;
					}
					fl = bi::find (Ent (fl), fld::classname, QS ("vr_flare")).ofs ();
				}
				if (E (ag)->vr_ag_prop)
				{
					qc::VR_AG_ShootProp (E (ag)->vr_ag_prop);
					sk1 = E (E (ag)->vr_ag_prop)->skin;
				}
				fl = bi::find (G->world, fld::classname, QS ("vr_flare")).ofs ();
				for (;;)
				{
					frame.loop ();
					if (!fl)
						break;
					if (E (fl)->owner.ofs () == ag)
					{
						n1 = n1 + 1.0f;
					}
					fl = bi::find (Ent (fl), fld::classname, QS ("vr_flare")).ofs ();
				}
				if (E (ag)->vr_ag_prop)
				{
					qc::VR_AG_ShootProp (E (ag)->vr_ag_prop);
					sk2 = E (E (ag)->vr_ag_prop)->skin;
				}
				fl = bi::find (G->world, fld::classname, QS ("vr_flare")).ofs ();
				for (;;)
				{
					frame.loop ();
					if (!fl)
						break;
					if (E (fl)->owner.ofs () == ag)
					{
						n2 = n2 + 1.0f;
					}
					fl = bi::find (Ent (fl), fld::classname, QS ("vr_flare")).ofs ();
				}
				draws = G->vr_ag_flare_draws;
				qc::VR_AG_AfterAttack ();
				G->self = Ent (os8);
				t0 = (n1 - n0) == 1.0f && (n2 - n1) == 1.0f;
				t0 = t0 && (sk1 == 1.0f);
				t0 = t0 && (sk2 == 2.0f);
				t1 = n1 - n0;
				bi::sprintf (QS ("its two flares: %g then %g fired, skins %g then %g"), t1, n2 - n1, sk1, sk2);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				thrown = G->world.ofs ();
				tw = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
				for (;;)
				{
					frame.loop ();
					if (!tw)
						break;
					t0 = E (tw)->weapon == WID_FLAREGUN;
					if (QI (t0))
					{
						t1 = qbi::vlen (E (tw)->origin - E (ag)->origin) < 128.0f;
					}
					if (t0 && t1)
					{
						thrown = tw;
					}
					tw = bi::find (Ent (tw), fld::classname, QS ("thrown_weapon")).ofs ();
				}
				t1 = E (thrown)->vr_depleted;
				t0 = ((thrown != G->world.ofs ()) && t1) && E (thrown)->skin == 2.0f;
				t1 = thrown != G->world.ofs ();
				bi::sprintf (QS ("the spent flare gun thrown away: %g (depleted %g, skin %g)"),
				             t1,
				             E (thrown)->vr_depleted,
				             E (thrown)->skin);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				t0 = E (ag)->vr_ag_prop.bits ();
				if (QI (t0))
				{
					t1 = E (E (ag)->vr_ag_prop)->weapon == main_;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (ag)->vr_ag_main_wid == 0.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = G->vr_ag_flare_draws == (draws + 1.0f);
				}
				t0 = t0 && t1;
				if (E (ag)->vr_ag_prop)
				{
					ternary_77549 = E (E (ag)->vr_ag_prop)->netname.id ();
				}
				else
				{
					ternary_77549 = QS ("none").id ();
				}
				bi::sprintf (QS ("then its own: %s in its hand"), ternary_77549);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				if (thrown)
				{
					bi::remove (Ent (thrown));
				}
				qc::VR_AGT_Remove (Ent (ag));
				qc::VR_FLT_ClearFlares ();
				G->vr_flt_e = qc::VR_NPT_Grunt (140.0f, -1.0f, 0.0f);
				G->vr_flt_t0 = 0.0f;
				qc::VR_FLT_Next ();
			}
			else if (s == 9.0f)
			{
				cg = G->vr_flt_e.ofs ();
				t1 = E (cg)->takedamage;
				t0 = (G->vr_flt_t0 == 0.0f) && t1;
				if (QI (t0))
				{
					t1 = E (cg)->health > 0.0f;
				}
				if (t0 && t1)
				{
					qc::T_Damage (Ent (cg), Ent (p), Ent (p), E (cg)->health + 20.0f);
				}
				t0 = E (cg)->health <= 0.0f;
				if (QI (t0))
				{
					bi::isragdoll (Ent (cg));
				}
				t0 = t0 && F (OFS_RETURN);
				if (QI (t0))
				{
					t1 = E (cg)->frame == 17.0f;
					if (!QI (t1))
					{
						t2 = E (cg)->frame == 28.0f;
					}
					t1 = t1 || t2;
				}
				dead = t0 && t1;
				if ((G->vr_flt_t0 == 0.0f) && dead)
				{
					G->vr_fg_ignited = 0.0f;
					G->vr_fg_hits = 0.0f;
					if (E (cg)->burn_fire)
					{
						bi::remove (E (cg)->burn_fire);
						Ent (cg).set (&qfields::burn_fire, G->world);
					}
					qc::VR_FLT_FlareAt ((E (cg)->absmin + E (cg)->absmax) * 0.5f);
					G->vr_flt_t0 = G->time;
					t0 = bi::isragdoll (Ent (cg));
					F (OFS_RETURN) = qc::VR_Burn_Can (Ent (cg));
					bi::dprint (
					    bi::sprintf (QS ("flaretest: a flare at the corpse (ragdoll %g, corpse %g, dying %g, can burn %g, takedamage %g, solid %g) at %v\n"),
					                 t0,
					                 E (cg)->vr_corpse,
					                 E (cg)->vr_corpse_dying,
					                 F (OFS_RETURN),
					                 E (cg)->takedamage,
					                 E (cg)->solid,
					                 (E (cg)->absmin + E (cg)->absmax) * 0.5f));
				}
				t0 = G->vr_flt_t0 > 0.0f;
				if (QI (t0))
				{
					t1 = E (cg)->burn_fire != G->world;
					if (!QI (t1))
					{
						t2 = G->time > (G->vr_flt_t0 + 1.0f);
					}
					t1 = t1 || t2;
				}
				if (t0 && t1)
				{
					t0 = (E (cg)->burn_fire != G->world) && (G->vr_fg_ignited == 1.0f);
					bi::isragdoll (Ent (cg));
					bi::sprintf (QS ("a flare into a corpse (ragdoll %g): on fire %g (%g hits) after %.2f s"),
					             F (OFS_RETURN),
					             float (E (cg)->burn_fire != G->world),
					             G->vr_fg_hits,
					             G->time - G->vr_flt_t0);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
					if (E (cg)->burn_fire)
					{
						bi::remove (E (cg)->burn_fire);
						Ent (cg).set (&qfields::burn_fire, G->world);
					}
					qc::VR_FLT_ClearFlares ();
					mid = (E (cg)->absmin + E (cg)->absmax) * 0.5f;
					bi::traceline (mid, mid - glm::vec3 (0.0f, 0.0f, 128.0f), 1.0f, Ent (cg));
					{
						const SelfScope selfScope3 {Ent (p)};
						lf = qc::VR_Flare_Launch (game::self (),
						                          G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f),
						                          glm::vec3 (1.0f, 0.0f, 0.0f),
						                          1.0f,
						                          glm::vec3 (0.0f, 0.0f, 0.0f))
						         .ofs ();
					}
					qc::VR_Flare_Stick (Ent (lf), glm::vec3 (0.0f, 0.0f, 1.0f), glm::vec3 (1.0f, 0.0f, 0.0f), 0.0f);
					G->vr_flt_t0 = G->time;
					bi::dprint (bi::sprintf (QS ("flaretest: a flare lying burning at %v, the corpse's middle %v\n"),
					                         E (lf)->origin,
					                         mid));
					qc::VR_FLT_Next ();
				}
			}
			else if (s == 10.0f)
			{
				cg2 = G->vr_flt_e.ofs ();
				t0 = E (cg2)->burn_fire != G->world;
				if (!QI (t0))
				{
					t1 = G->time > (G->vr_flt_t0 + 2.0f);
				}
				if (t0 || t1)
				{
					t0 = E (cg2)->burn_fire != G->world;
					bi::sprintf (QS ("a corpse on a flare lying burning: on fire %g after %.2f s"),
					             float (E (cg2)->burn_fire != G->world),
					             G->time - G->vr_flt_t0);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
					if (E (cg2)->burn_fire)
					{
						bi::remove (E (cg2)->burn_fire);
						Ent (cg2).set (&qfields::burn_fire, G->world);
					}
					qc::VR_AGT_Remove (Ent (cg2));
					qc::VR_FLT_End ();
					return;
				}
				// (a safety net only: a stuck step)
			}
		}
	}
s777039:
	if (G->vr_flt_frames > 864.0f)
	{
		bi::sprintf (QS ("step %g timed out"), G->vr_flt_step);
		qc::VR_FLT_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_FLT_End ();
	}
}

// vr_flaregun_test.qc:718
void VR_FlareGun_TestFrame ()
{
	QCPP_FN (VR_FlareGun_TestFrame);
	int ternary;
	float req = qbi::cvar_hget (G->cvarh_vr_flare_test);
	if ((req == 7.0f) || (req == 8.0f) || (req == 10.0f))
	{
		qc::VR_FLC_Frame ();
		return;
	}
	G->vr_flc_frames = 0.0f;
	if (req != 0.0f)
	{
		bi::cvar_set (QS ("vr_flare_test"), QS ("0"));
		G->vr_flt_player = Ent (bi::find (G->world, fld::classname, QS ("player")).ofs ());
		// (the nail pistol test's helpers: VR_NPT_Grunt)
		G->vr_npt_player = G->vr_flt_player;
		if (!G->vr_flt_player)
		{
			bi::dprint (QS ("flaretest: no player\n"));
			return;
		}
		if ((req >= 2.0f) && (req <= 4.0f))
		{
			qc::VR_FLT_Give (req);
			return;
		}
		if ((req == 6.0f) || (req == 9.0f))
		{
			if (req == 9.0f)
			{
				// (9: the map's lights all but out: the flares light a dark room)
				bi::lightstyle (0.0f, QS ("b"));
			}
			qc::VR_FLT_Scene ();
			return;
		}
		if (req == 5.0f)
		{
			ternary = QS ("flaremuzzle").id ();
		}
		else
		{
			ternary = QS ("flaretest").id ();
		}
		qc::VR_Test_Begin (Str (ternary));
		G->vr_flt_mode = req;
		G->vr_flt_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		G->vr_flt_stick = qbi::cvar_hget (G->cvarh_vr_flare_stick_time);
		G->vr_flt_air = qbi::cvar_hget (G->cvarh_vr_flare_air_time);
		G->vr_flt_fall = qbi::cvar_hget (G->cvarh_vr_flare_air_fall);
		G->vr_flt_agfg = qbi::cvar_hget (G->cvarh_vr_agrunt_flaregun);
		G->vr_flt_dual = qbi::cvar_hget (G->cvarh_vr_agrunt_dual_chance);
		bi::cvar_set (QS ("vr_weapon_grip_mode"), QS ("1"));
		G->vr_flt_notarget = (float)((int)E (G->vr_flt_player)->flags & (int)qk::FL_NOTARGET) != 0.0f;
		G->vr_flt_player.set (&qfields::flags, (float)((int)E (G->vr_flt_player)->flags | (int)qk::FL_NOTARGET));
		qc::VR_NPT_Freeze (1.0f);
		G->vr_flt_barrel1 = -1.0f;
		G->vr_flt_barrel0 = -1.0f;
		G->vr_flt_step = 1.0f;
		G->vr_flt_frames = 0.0f;
	}
	if (!QI (G->vr_flt_step))
	{
		return;
	}
	const SelfScope selfScope (G->vr_flt_player);
	G->vr_flt_frames = G->vr_flt_frames + 1.0f;
	if (G->vr_flt_mode == 5.0f)
	{
		qc::VR_FLM_Frame (game::self ());
	}
	else
	{
		qc::VR_FLT_Frame ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
