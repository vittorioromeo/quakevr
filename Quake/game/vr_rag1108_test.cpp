// vr_rag1108_test.cpp -- the game code of QuakeC's vr_rag1108_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_melee.h"
#include "gview/vr_rag1108_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"
#include "decls/vr_armedgrunt.h"
#include "../vr/cvars/vr_cvars_adgun.hpp"
#include "../vr/cvars/vr_cvars_worn.hpp"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_R18_Left = 20850;
constexpr int VR_R18_Tank = 20851;
constexpr int VR_R18_RemoveBegin = 20852;
constexpr int VR_R18_RemoveFrame = 20853;
constexpr int VR_R18_TankBegin = 20854;
constexpr int VR_R18_TankCheck = 20855;
constexpr int VR_R18_TankFrame = 20856;
constexpr int VR_R18_Corpse = 20857;
constexpr int VR_R18_Hit = 20858;
constexpr int VR_R18_GibBegin = 20859;
constexpr int VR_R18_GibFrame = 20860;
constexpr int VR_R18_Shove = 20861;
constexpr int VR_R18_ShoveBegin = 20862;
constexpr int VR_R18_ShoveFrame = 20863;
constexpr int VR_Rag1108_TestFrame = 20864;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;

// (enftank) The tank case's last step: the grunt's and the enforcer's tanks where they were (to the wearer's right,
// along its facing), before the enforcer's own side is moved; the side it had (put back after).
struct TankShift
{
	float gruntRight {0.f}, gruntAhead {0.f}, enfRight {0.f}, enfAhead {0.f}, side {0.f};
};
TankShift tankShift;

// (ogresaw) Case 6's: where the ogre's (0) and the grunt's (1) packs and tanks were before the ogre's fit is moved.
struct FitShift
{
	glm::vec3 pack[2] {}, tank[2] {};
	float packX {0.f}, tankSide {0.f}, scale {0.f}, size {0.f};
};
FitShift fitShift;
} // namespace

namespace qc
{

// (enftank) The tank `t` on `g`: how far to its right (`ahead` set to how far along its facing), C++ only.
float VR_R18_TankRight (Ent g_, Ent t, float& ahead)
{
	QCPP_VM ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	ahead = qdot (E (t)->origin - E (g_)->origin, G->v_forward);
	return qdot (E (t)->origin - E (g_)->origin, G->v_right);
}

// (ogresaw) Case 6: an armed ogre and a grunt with flamethrowers, their backs to you. The ogre's pack and tank lie on its
// back; its own pack fit and tank cvars move and size its own and leave the grunt's.
void VR_R18_OgreFitBegin (Ent p)
{
	QCPP_VM ();
	qc::VR_Test_Begin (Str::engine ("ogrefit"));
	G->vr_r18_a = qc::VR_WPT_SpawnKind (p, armed::ogre, 26.0f, -40.0f, 150.0f, 1.0f);
	G->vr_r18_b = qc::VR_WPT_SpawnKind (p, 0.0f, 26.0f, 40.0f, 150.0f, 1.0f);
	G->vr_r18_state = 50.0f;
	G->vr_r18_frames = 0.0f;
}

static void ogreFitSet (const char* name, float value)
{
	bi::cvar_set (Str::engine (name), Str (QI (bi::ftos (value).bits ())));
}

void VR_R18_OgreFitFrame (Ent)
{
	QCPP_VM ();
	G->vr_r18_frames = G->vr_r18_frames + 1.0f;
	const Ent who[2] = {G->vr_r18_a, G->vr_r18_b};
	Ent tank[2] {}, pack[2] {};
	bool all = true;
	for (int i = 0; i < 2; i++)
	{
		tank[i] = qc::VR_R18_Tank (who[i]);
		pack[i] = E (who[i])->vr_wp_pack;
		all = all && tank[i].bits () && pack[i].bits () && !E (pack[i])->vr_wp_baked;
	}
	if (!all && G->vr_r18_frames <= 144.0f)
	{
		return;
	}
	if (!all)
	{
		qc::VR_Test_Check (0.0f, Str::engine ("the ogre and the grunt wear a pack and a tank"));
		qc::VR_Test_Verdict ();
		G->vr_r18_state = 0.0f;
		return;
	}
	if (G->vr_r18_frames < 36.0f && G->vr_r18_state == 50.0f)
	{
		return; // (their packs placed on their drawn backs)
	}
	if (G->vr_r18_state == 50.0f)
	{
		const Ent g_ = who[0], t = tank[0], pk = pack[0];
		// Its back's surface (the plane through its two anchors): how far from it the pack's box is at its own middle's
		// height, and the tank's front.
		const glm::vec3 lo = (qc::modelvertex (g_, E (t)->vr_tw_lo.x) + qc::modelvertex (g_, E (t)->vr_tw_lo.y)) * 0.5f;
		const glm::vec3 hi = (qc::modelvertex (g_, E (t)->vr_tw_hi.x) + qc::modelvertex (g_, E (t)->vr_tw_hi.y)) * 0.5f;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		const glm::vec3 fw = G->v_forward, rt = G->v_right, up = qbi::normalize (hi - lo);
		const glm::vec3 f = qbi::normalize (fw - up * qdot (fw, up));
		const float packHalf = bi::modelbounds (pk, 1.0f).z * 0.5f * E (pk)->vr_wp_size;
		const glm::vec3 at = lo + up * (qdot (E (pk)->origin - lo, up) + packHalf);
		const float gap = bi::ragdollbone (g_, at, qk::QVR_WORNPACK_AT);
		const float out = bi::ragdollbone (g_, at - f * 6.0f, qk::QVR_WORNPACK_AT);
		const float front = qdot (lo - E (t)->origin, f) - E (t)->maxs.x;
		const float right = qdot (E (t)->origin - lo, rt);
		const float off = bi::ragdollbone (g_, E (t)->origin, qk::QVR_WORNPACK_AT);
		qc::VR_Test_Check (gap >= 0.0f && gap <= 1.5f && out == 0.0f,
		                   bi::sprintf (Str::engine ("the ogre's pack lies on its back (%.1f units off it; %.1f from 6 units behind it)"),
		                                gap,
		                                out));
		qc::VR_Test_Check (front > -3.0f && front < 1.5f && right > 3.0f && off >= 1.0f,
		                   bi::sprintf (Str::engine ("its tank lies on its back beside the pack (front %.1f off, %.1f right, %.1f off the pack)"),
		                                front,
		                                right,
		                                off));
		fitShift.packX = qvr::vr_worn_backpack_ogre_x.value;
		fitShift.tankSide = qvr::vr_adgun_tank_worn_ogre_side.value;
		fitShift.scale = qvr::vr_worn_backpack_ogre_scale.value;
		fitShift.size = E (pk)->vr_wp_size;
		for (int i = 0; i < 2; i++)
		{
			fitShift.pack[i] = E (pack[i])->origin - E (who[i])->origin;
			fitShift.tank[i] = E (tank[i])->origin - E (who[i])->origin;
		}
		ogreFitSet ("vr_worn_backpack_ogre_x", fitShift.packX - 3.0f);
		ogreFitSet ("vr_adgun_tank_worn_ogre_side", fitShift.tankSide + 4.0f);
		G->vr_r18_state = 51.0f;
		G->vr_r18_frames = 0.0f;
		return;
	}
	if (G->vr_r18_state == 51.0f && G->vr_r18_frames >= 4.0f)
	{
		float moved[4];
		for (int i = 0; i < 2; i++)
		{
			moved[i] = qbi::vlen (E (pack[i])->origin - E (who[i])->origin - fitShift.pack[i]);
			moved[2 + i] = qbi::vlen (E (tank[i])->origin - E (who[i])->origin - fitShift.tank[i]);
		}
		qc::VR_Test_Check (moved[0] > 2.5f && moved[0] < 3.5f && moved[1] < 0.5f,
		                   bi::sprintf (Str::engine ("Ogres: Pack Fit out by 3: its pack moves %.2f, the grunt's %.2f"),
		                                moved[0],
		                                moved[1]));
		qc::VR_Test_Check (moved[2] > 3.5f && moved[2] < 4.5f && moved[3] < 0.5f,
		                   bi::sprintf (Str::engine ("Ogres: Fuel Tank right by 4: its tank moves %.2f, the grunt's %.2f"),
		                                moved[2],
		                                moved[3]));
		ogreFitSet ("vr_worn_backpack_ogre_x", fitShift.packX);
		ogreFitSet ("vr_adgun_tank_worn_ogre_side", fitShift.tankSide);
		ogreFitSet ("vr_worn_backpack_ogre_scale", fitShift.scale + 0.2f);
		G->vr_r18_state = 52.0f;
		G->vr_r18_frames = 0.0f;
		return;
	}
	if (G->vr_r18_state == 52.0f && G->vr_r18_frames >= 12.0f)
	{
		const float grown = E (pack[0])->vr_wp_size - fitShift.size;
		qc::VR_Test_Check (grown > 0.19f && grown < 0.21f,
		                   bi::sprintf (Str::engine ("Ogres: Size up by 0.2: its pack's by %.2f"), grown));
		ogreFitSet ("vr_worn_backpack_ogre_scale", fitShift.scale);
		qc::VR_Test_Verdict ();
		G->vr_r18_state = 0.0f;
	}
}

// vr_rag1108_test.qc:27
float VR_R18_Left (Ent g_)
{
	QCPP_FN (VR_R18_Left);
	float n = 0.0f;
	int k = bi::find (G->world, fld::classname, QS ("vr_wornpack")).ofs ();
	while (frame.turn () && k)
	{
		if (E (k)->vr_wp_wearer == g_)
		{
			n = (float)((int)n | (int)2.0f);
		}
		k = bi::find (Ent (k), fld::classname, QS ("vr_wornpack")).ofs ();
	}
	int w = bi::find (G->world, fld::classname, QS ("vr_ag_weapon")).ofs ();
	while (frame.turn () && w)
	{
		if (E (w)->owner == g_)
		{
			n = (float)((int)n | (int)4.0f);
		}
		w = bi::find (Ent (w), fld::classname, QS ("vr_ag_weapon")).ofs ();
	}
	int t = bi::find (G->world, fld::classname, QS ("vr_fueltank_worn")).ofs ();
	while (frame.turn () && t)
	{
		if (E (t)->owner == g_)
		{
			n = (float)((int)n | (int)1.0f);
		}
		t = bi::find (Ent (t), fld::classname, QS ("vr_fueltank_worn")).ofs ();
	}
	return n;
}

// vr_rag1108_test.qc:45
Ent VR_R18_Tank (Ent g_)
{
	QCPP_FN (VR_R18_Tank);
	int t = bi::find (G->world, fld::classname, QS ("vr_fueltank_worn")).ofs ();
	while (frame.turn () && t)
	{
		if (E (t)->owner == g_)
		{
			return Ent (t);
		}
		t = bi::find (Ent (t), fld::classname, QS ("vr_fueltank_worn")).ofs ();
	}
	return G->world;
}

// vr_rag1108_test.qc:54
void VR_R18_RemoveBegin (Ent p)
{
	QCPP_FN (VR_R18_RemoveBegin);
	qc::VR_Test_Begin (QS ("rag1108rm"));
	G->vr_r18_a = qc::VR_WPT_SpawnKind (p, qk::VR_AM_GRUNT, WID_ADPYRO, -50.0f, 140.0f, 1.0f);
	G->vr_r18_b = qc::VR_WPT_SpawnKind (p, qk::VR_AM_GRUNT, WID_SHOTGUN, 50.0f, 140.0f, 1.0f);
	G->vr_r18_c = qc::VR_WPT_SpawnKind (p, qk::VR_AM_GRUNT, WID_ADPYRO, 0.0f, 220.0f, 1.0f);
	G->vr_r18_state = 10.0f;
	G->vr_r18_frames = 0.0f;
}

// vr_rag1108_test.qc:64
void VR_R18_RemoveFrame (Ent p)
{
	QCPP_FN (VR_R18_RemoveFrame);
	float t0;
	G->vr_r18_frames = G->vr_r18_frames + 1.0f;
	if (G->vr_r18_state == 10.0f)
	{
		if ((qc::VR_R18_Left (G->vr_r18_a) != 7.0f) || (qc::VR_R18_Left (G->vr_r18_c) != 7.0f) ||
		    !((float)((int)qc::VR_R18_Left (G->vr_r18_b) & (int)2.0f)))
		{
			if (G->vr_r18_frames > 144.0f)
			{
				t0 = qc::VR_R18_Left (G->vr_r18_a);
				float t1 = qc::VR_R18_Left (G->vr_r18_b);
				F (OFS_RETURN) = qc::VR_R18_Left (G->vr_r18_c);
				bi::sprintf (QS ("timed out waiting for the packs and tanks (a %g, b %g, c %g)"), t0, t1, F (OFS_RETURN));
				qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
				qc::VR_Test_Verdict ();
				G->vr_r18_state = 0.0f;
			}
			return;
		}
		G->vr_r18_rips = G->vr_wp_rips;
		qc::VR_Toolgun_Remove (G->vr_r18_a);
		t0 = qc::VR_R18_Left (G->vr_r18_a) == 0.0f;
		F (OFS_RETURN) = qc::VR_R18_Left (G->vr_r18_a);
		bi::sprintf (QS ("the toolgun's remover takes the pack, weapon and tank with it (left %g)"), F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_r18_b.set (&qfields::health, 10.0f);
		// (dies whole: its pack takeable on its back)
		qc::T_Damage (G->vr_r18_b, p, p, 11.0f);
		// (a raw remove: the pack's and the weapon's own think take them)
		bi::remove (G->vr_r18_c);
		G->vr_r18_state = 11.0f;
		G->vr_r18_frames = 0.0f;
		return;
	}
	if (G->vr_r18_state == 11.0f)
	{
		if (QCPP_ENOT (E (G->vr_r18_b)->vr_wp_pack) || (E (E (G->vr_r18_b)->vr_wp_pack)->vr_wp_state != qk::VR_WP_DEAD))
		{
			if (G->vr_r18_frames > 144.0f)
			{
				qc::VR_Test_Check (0.0f, QS ("timed out waiting for the dead one's pack"));
				G->vr_r18_state = 13.0f;
			}
			return;
		}
		t0 = qc::VR_R18_Left (G->vr_r18_c) == 0.0f;
		F (OFS_RETURN) = qc::VR_R18_Left (G->vr_r18_c);
		bi::sprintf (QS ("a raw remove: its pack, weapon and tank gone by themselves (left %g)"), F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int body = G->vr_r18_b.ofs ();
		// (vr_scene_clean corpses)
		qc::VR_Scene_Remove (Ent (body));
		qc::VR_Test_Check (float (qc::VR_R18_Left (Ent (body)) == 0.0f),
		                   QS ("the scene's cleanup takes a dead wearer's pack with it"));
		G->vr_r18_state = 12.0f;
		G->vr_r18_frames = 0.0f;
		return;
	}
	if (G->vr_r18_state == 12.0f)
	{
		if (G->vr_r18_frames == 72.0f)
		{
			float i = 0.0f;
			while (frame.turn () && (i < 24.0f))
			{
				int f = bi::spawn ().ofs ();
				Ent (f).set (&qfields::classname, QS ("vr_r18_filler"));
				i = i + 1.0f;
			}
		}
		if (G->vr_r18_frames < 108.0f)
		{
			return;
		}
		t0 = G->vr_wp_rips == G->vr_r18_rips;
		bi::sprintf (QS ("no pack torn off as the edicts were made again (rips %g -> %g)"), G->vr_r18_rips, G->vr_wp_rips);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float items = 0.0f;
		int k = bi::find (G->world, fld::classname, QS ("vr_wornpack")).ofs ();
		while (frame.turn () && k)
		{
			// (the map's own armed ones wear theirs)
			if (!QI ((float)((int)E (E (k)->vr_wp_wearer)->flags & (int)qk::FL_MONSTER)))
			{
				items = items + 1.0f;
			}
			k = bi::find (Ent (k), fld::classname, QS ("vr_wornpack")).ofs ();
		}
		t0 = items == 0.0f;
		bi::sprintf (QS ("no worn pack left without a wearer (%g)"), items);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int f2 = bi::find (G->world, fld::classname, QS ("vr_r18_filler")).ofs ();
		while (frame.turn () && f2)
		{
			Ent (f2).set (&qfields::classname, QS ("vr_r18_gone"));
			bi::remove (Ent (f2));
			f2 = bi::find (Ent (f2), fld::classname, QS ("vr_r18_filler")).ofs ();
		}
		G->vr_r18_state = 13.0f;
	}
	if (G->vr_r18_state == 13.0f)
	{
		qc::VR_Test_Verdict ();
		G->vr_r18_state = 0.0f;
	}
}

// vr_rag1108_test.qc:151
void VR_R18_TankBegin (Ent p)
{
	QCPP_FN (VR_R18_TankBegin);
	qc::VR_Test_Begin (QS ("rag1108tank"));
	G->vr_r18_a = qc::VR_WPT_SpawnKind (p, qk::VR_AM_GRUNT, WID_ADPYRO, -100.0f, 150.0f, 1.0f);
	G->vr_r18_b = qc::VR_WPT_SpawnKind (p, qk::VR_AM_KNIGHT, WID_ADPYRO, -50.0f, 150.0f, 1.0f);
	G->vr_r18_c = qc::VR_WPT_SpawnKind (p, qk::VR_AM_DKNIGHT, WID_ADPYRO, 0.0f, 150.0f, 1.0f);
	G->vr_r18_d = qc::VR_WPT_SpawnKind (p, qk::VR_AM_ENFORCER, WID_ADPYRO, 50.0f, 150.0f, 1.0f);
	G->vr_r18_e = qc::VR_WPT_SpawnKind (p, qk::VR_AM_GRUNT, WID_ADFUMIGATOR, 100.0f, 150.0f, 1.0f);
	G->vr_r18_state = 20.0f;
	G->vr_r18_frames = 0.0f;
}

// vr_rag1108_test.qc:164
void VR_R18_TankCheck (Ent g_, Str what)
{
	QCPP_FN (VR_R18_TankCheck);
	int t1 = I (87690); // (read before written on a path: the VM's slot)
	int t = qc::VR_R18_Tank (g_).ofs ();
	if (!t)
	{
		bi::sprintf (QS ("%s wears a tank"), what);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		return;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	float right = qdot (E (t)->origin - E (g_)->origin, G->v_right);
	float t0 = right > 3.0f;
	bi::sprintf (QS ("%s's tank is to its right (%.1f units)"), what, right);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = E (g_)->vr_wp_pack.bits ();
	if (QI (t0))
	{
		t1 = QI (!E (E (g_)->vr_wp_pack)->vr_wp_baked);
	}
	if (t0 && QF (t1))
	{
		float off = bi::ragdollbone (g_, E (t)->origin, qk::QVR_WORNPACK_AT);
		t0 = off >= 1.0f;
		bi::sprintf (QS ("%s's tank's middle is off its pack's box (%.1f units)"), what, off);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (g_ == G->vr_r18_d) // (enftank: the enforcer's on its pack's back, wholly out of it: its front face too)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			off = bi::ragdollbone (g_, E (t)->origin + G->v_forward * E (t)->maxs.x, qk::QVR_WORNPACK_AT);
			qc::VR_Test_Check (off >= 0.25f,
			                   bi::sprintf (Str::engine ("%s's tank is wholly out of its pack (its front %.1f units off)"),
			                                what,
			                                off));
		}
	}
}

// vr_rag1108_test.qc:182
void VR_R18_TankFrame (Ent)
{
	QCPP_FN (VR_R18_TankFrame);
	int t90, t91, t92;
	G->vr_r18_frames = G->vr_r18_frames + 1.0f;
	if (G->vr_r18_state == 20.0f)
	{
		float t0 = qc::VR_R18_Tank (G->vr_r18_a).bits ();
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_R18_Tank (G->vr_r18_b).ofs ();
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			t90 = qc::VR_R18_Tank (G->vr_r18_c).ofs ();
		}
		t0 = t0 && QF (t90);
		if (QI (t0))
		{
			t91 = qc::VR_R18_Tank (G->vr_r18_d).ofs ();
		}
		t0 = t0 && QF (t91);
		if (QI (t0))
		{
			t92 = qc::VR_R18_Tank (G->vr_r18_e).ofs ();
		}
		float all = t0 && QF (t92);
		if ((!all) && (G->vr_r18_frames <= 144.0f))
		{
			return;
		}
		if (G->vr_r18_frames < 36.0f)
		{
			// (their packs placed on their drawn backs)
			return;
		}
		qc::VR_R18_TankCheck (G->vr_r18_a, QS ("a grunt's flamethrower"));
		qc::VR_R18_TankCheck (G->vr_r18_b, QS ("a knight's flamethrower"));
		qc::VR_R18_TankCheck (G->vr_r18_c, QS ("a death knight's flamethrower"));
		qc::VR_R18_TankCheck (G->vr_r18_d, QS ("an enforcer's flamethrower"));
		qc::VR_R18_TankCheck (G->vr_r18_e, QS ("a grunt's poison sprayer"));
		bi::localcmd (QS ("screenshot\n"));
		G->vr_r18_state = 21.0f;
		G->vr_r18_frames = 0.0f;
		return;
	}
	// (the screenshot taken)
	if ((G->vr_r18_state == 21.0f) && (G->vr_r18_frames >= 4.0f))
	{
		// (enftank) The enforcer's own tank side moved 4 units: its tank follows, the grunt's stays.
		const Ent a = G->vr_r18_a, d = G->vr_r18_d, ta = qc::VR_R18_Tank (a), td = qc::VR_R18_Tank (d);
		if (ta.bits () && td.bits ())
		{
			tankShift.gruntRight = qc::VR_R18_TankRight (a, ta, tankShift.gruntAhead);
			tankShift.enfRight = qc::VR_R18_TankRight (d, td, tankShift.enfAhead);
			tankShift.side = qbi::cvar_hget (G->cvarh_vr_adgun_tank_worn_enforcer_side);
			bi::cvar_set (Str::engine ("vr_adgun_tank_worn_enforcer_side"),
			              Str (QI (bi::ftos (tankShift.side + 4.0f).bits ())));
			G->vr_r18_state = 22.0f;
			G->vr_r18_frames = 0.0f;
			return;
		}
		qc::VR_Test_Verdict ();
		G->vr_r18_state = 0.0f;
	}
	if ((G->vr_r18_state == 22.0f) && (G->vr_r18_frames >= 3.0f))
	{
		const Ent a = G->vr_r18_a, d = G->vr_r18_d, ta = qc::VR_R18_Tank (a), td = qc::VR_R18_Tank (d);
		float gAhead = 0.0f, eAhead = 0.0f;
		const float gRight = ta.bits () ? qc::VR_R18_TankRight (a, ta, gAhead) : -100.0f;
		const float eRight = td.bits () ? qc::VR_R18_TankRight (d, td, eAhead) : -100.0f;
		bi::cvar_set (Str::engine ("vr_adgun_tank_worn_enforcer_side"), Str (QI (bi::ftos (tankShift.side).bits ())));
		const float eMoved = eRight - tankShift.enfRight;
		qc::VR_Test_Check (eMoved > 3.5f && eMoved < 4.5f && qbi::fabs (eAhead - tankShift.enfAhead) < 0.5f,
		                   bi::sprintf (Str::engine ("the enforcer's tank side moved 4: its tank moves %.2f to its right, %.2f along"),
		                                eMoved,
		                                eAhead - tankShift.enfAhead));
		const float gMoved = qbi::fabs (gRight - tankShift.gruntRight) + qbi::fabs (gAhead - tankShift.gruntAhead);
		qc::VR_Test_Check (gMoved < 0.5f,
		                   bi::sprintf (Str::engine ("... the grunt's tank stays (moved %.3f; right %.1f)"), gMoved, gRight));
		qc::VR_Test_Verdict ();
		G->vr_r18_state = 0.0f;
	}
}

// vr_rag1108_test.qc:215
Ent VR_R18_Corpse (Ent p, float side)
{
	QCPP_FN (VR_R18_Corpse);
	// (killed whole once it has started: VR_R18_GibFrame)
	return qc::VR_WPT_SpawnKind (p, qk::VR_AM_GRUNT, -1.0f, side, 120.0f, 0.0f);
}

// vr_rag1108_test.qc:221
void VR_R18_Hit (Ent p, Ent g_, float d, float blast)
{
	QCPP_FN (VR_R18_Hit);
	float ternary;
	if (blast != 0.0f)
	{
		ternary = qk::QVR_HITKIND_SPLASH;
	}
	else
	{
		ternary = qk::QVR_HITKIND_SHOT;
	}
	qc::VR_Hit_BeginAs (ternary, 0.0f);
	qc::T_Damage (g_, p, p, d);
	qc::VR_Hit_End ();
}

// vr_rag1108_test.qc:228
void VR_R18_GibBegin (Ent p)
{
	QCPP_FN (VR_R18_GibBegin);
	qc::VR_Test_Begin (QS ("rag1108gib"));
	bi::cvar_set (QS ("vr_corpse_gib_overkill"), QS ("50"));
	bi::cvar_set (QS ("vr_corpse_gib_hit_min"), QS ("35"));
	G->vr_r18_a = qc::VR_R18_Corpse (p, -60.0f);
	G->vr_r18_b = qc::VR_R18_Corpse (p, 0.0f);
	G->vr_r18_c = qc::VR_R18_Corpse (p, 60.0f);
	G->vr_r18_state = 30.0f;
	G->vr_r18_frames = 0.0f;
}

// vr_rag1108_test.qc:240
void VR_R18_GibFrame (Ent p)
{
	QCPP_FN (VR_R18_GibFrame);
	G->vr_r18_frames = G->vr_r18_frames + 1.0f;
	if (G->vr_r18_frames == 5.0f)
	{
		float k = 0.0f;
		while (frame.turn () && (k < 3.0f))
		{
			int g_ = k == 0.0f ? G->vr_r18_a.ofs () : (k == 1.0f ? G->vr_r18_b.ofs () : G->vr_r18_c.ofs ());
			Ent (g_).set (&qfields::health, 10.0f);
			// (dies whole)
			qc::T_Damage (Ent (g_), p, p, 11.0f);
			k = k + 1.0f;
		}
	}
	float ready = ((E (G->vr_r18_a)->vr_corpse == 2.0f) || E (G->vr_r18_a)->vr_corpse_dying) &&
	              ((E (G->vr_r18_b)->vr_corpse == 2.0f) || E (G->vr_r18_b)->vr_corpse_dying) &&
	              ((E (G->vr_r18_c)->vr_corpse == 2.0f) || E (G->vr_r18_c)->vr_corpse_dying);
	if (!QI (ready))
	{
		if (G->vr_r18_frames > 720.0f)
		{
			bi::isragdoll (G->vr_r18_a);
			bi::sprintf (QS ("timed out waiting for the corpses (%s health %g corpse %g dying %g ragdoll %g)"),
			             E (G->vr_r18_a)->classname.bits (),
			             E (G->vr_r18_a)->health,
			             E (G->vr_r18_a)->vr_corpse,
			             E (G->vr_r18_a)->vr_corpse_dying,
			             F (OFS_RETURN));
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Verdict ();
			G->vr_r18_state = 0.0f;
		}
		return;
	}
	float gibbed = 0.0f;
	float i = 0.0f;
	while (frame.turn ())
	{
		float t1 = !gibbed;
		if (!((i < 24.0f) && t1))
			break;
		qc::VR_R18_Hit (p, G->vr_r18_a, 10.0f, 0.0f);
		gibbed = G->vr_corpse_last_gibbed;
		i = i + 1.0f;
	}
	float t0 = !gibbed && (E (G->vr_r18_a)->vr_corpse_hp <= 0.0f);
	bi::sprintf (QS ("24 small hits (%.1f each) wear its pool out (%.1f) but never gib it"),
	             G->vr_corpse_last_hit,
	             E (G->vr_r18_a)->vr_corpse_hp);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_R18_Hit (p, G->vr_r18_a, 30.0f, 0.0f);
	t0 = !G->vr_corpse_last_gibbed;
	bi::sprintf (QS ("a hit of %.1f (under the per-hit least) on it worn out: whole"), G->vr_corpse_last_hit);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_R18_Hit (p, G->vr_r18_a, 42.0f, 0.0f);
	bi::sprintf (QS ("a solid hit of %.1f on it worn out: gibbed"), G->vr_corpse_last_hit);
	qc::VR_Test_Check (G->vr_corpse_last_gibbed, Str (QI (F (OFS_RETURN))));
	qc::VR_R18_Hit (p, G->vr_r18_b, 45.0f, 0.0f);
	t0 = !G->vr_corpse_last_gibbed;
	bi::sprintf (QS ("a fresh one, a hit of %.1f: whole"), G->vr_corpse_last_hit);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_R18_Hit (p, G->vr_r18_b, 60.0f, 0.0f);
	bi::sprintf (QS ("a hit of %.1f (past the overkill): gibbed"), G->vr_corpse_last_hit);
	qc::VR_Test_Check (G->vr_corpse_last_gibbed, Str (QI (F (OFS_RETURN))));
	float blasts = 0.0f;
	gibbed = 0.0f;
	while (frame.turn () && (!gibbed) && (blasts < 12.0f))
	{
		qc::VR_R18_Hit (p, G->vr_r18_c, 30.0f, 1.0f);
		blasts = blasts + 1.0f;
		gibbed = G->vr_corpse_last_gibbed;
	}
	t0 = gibbed && (blasts > 1.0f);
	bi::sprintf (QS ("blasts of %.1f gib it as its pool runs out (%g blasts)"), G->vr_corpse_last_hit, blasts);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
	G->vr_r18_state = 0.0f;
}

// vr_rag1108_test.qc:298
void VR_R18_Shove (Ent p, Ent g_, float hand, float push)
{
	QCPP_FN (VR_R18_Shove);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	const SelfScope selfScope (p);
	qc::VR_Bash_Hit (g_, E (g_)->origin + glm::vec3 (0.0f, 0.0f, 16.0f), G->v_forward, qk::QVR_HITKIND_SHOVE, hand, 0.0f, push);
}

// vr_rag1108_test.qc:307
void VR_R18_ShoveBegin (Ent p)
{
	QCPP_FN (VR_R18_ShoveBegin);
	qc::VR_Test_Begin (QS ("rag1108shove"));
	G->vr_r18_old = qbi::cvar_hget (G->cvarh_vr_ragdoll_active_getup);
	bi::cvar_set (QS ("vr_ragdoll_active_getup"), QS ("1"));
	G->vr_r18_a = qc::VR_WPT_SpawnKind (p, qk::VR_AM_GRUNT, WID_SHOTGUN, 0.0f, 110.0f, 0.0f);
	G->vr_r18_state = 40.0f;
	G->vr_r18_frames = 0.0f;
	G->vr_r18_n = G->vr_kd_getup_shoves;
}

// vr_rag1108_test.qc:318
void VR_R18_ShoveFrame (Ent p)
{
	QCPP_FN (VR_R18_ShoveFrame);
	float t0;
	G->vr_r18_frames = G->vr_r18_frames + 1.0f;
	int g_ = G->vr_r18_a.ofs ();
	if (G->vr_r18_frames > 1440.0f)
	{
		int tb = G->vr_r18_state >= 45.0f ? G->vr_r18_b.ofs () : G->vr_r18_a.ofs ();
		bi::isragdoll (Ent (tb));
		bi::sprintf (QS ("timed out in state %g (knockdown %g, rise %g, ragdoll %g, health %g, until %.1f now %.1f)"),
		             G->vr_r18_state,
		             E (tb)->vr_knockdown,
		             E (tb)->vr_kd_rise,
		             F (OFS_RETURN),
		             E (tb)->health,
		             E (tb)->vr_kd_until,
		             G->time);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		G->vr_r18_state = 49.0f;
	}
	if ((G->vr_r18_state == 40.0f) && (G->vr_r18_frames >= 3.0f))
	{
		qc::VR_Test_Check (qc::VR_Knockdown_Start (Ent (g_)), QS ("knocked down"));
		Ent (g_).set (&qfields::vr_kd_until, G->time + 0.5f);
		G->vr_r18_state = 41.0f;
		G->vr_r18_frames = 0.0f;
		return;
	}
	if ((G->vr_r18_state == 41.0f) || (G->vr_r18_state == 43.0f))
	{
		if ((E (g_)->vr_knockdown != 1.0f) || !E (g_)->vr_kd_rise)
		{
			G->vr_r18_n = 0.0f;
			if ((E (g_)->vr_knockdown == 0.0f) && (E (g_)->vr_kd_rise == 0.0f) && (G->vr_r18_frames > 360.0f))
			{
				qc::VR_Test_Check (0.0f, QS ("it got up before the shove"));
				G->vr_r18_state = 49.0f;
			}
			return;
		}
		G->vr_r18_n = G->vr_r18_n + 1.0f;
		if (G->vr_r18_n < (G->vr_r18_state == 41.0f ? 24.0f : G->vr_r18_late))
		{
			return;
		}
		float before = G->vr_kd_getup_shoves;
		qc::VR_R18_Shove (p, Ent (g_), G->vr_r18_state == 41.0f ? -1.0f : 0.0f, G->vr_r18_state == 41.0f ? 1.0f : 0.699999988f);
		if (G->vr_r18_state == 41.0f)
		{
			t0 = ((G->vr_kd_getup_shoves == (before + 1.0f)) && (G->vr_kd_getup_shove_how == 1.0f) &&
			      (E (g_)->vr_knockdown == 1.0f)) &&
			     !E (g_)->vr_kd_rise;
			bi::sprintf (QS ("a two-hand shove early in its rise: back down (how %g, knockdown %g, rise %g)"),
			             G->vr_kd_getup_shove_how,
			             E (g_)->vr_knockdown,
			             E (g_)->vr_kd_rise);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			Ent (g_).set (&qfields::vr_kd_until, G->time + 0.5f);
			G->vr_r18_state = 43.0f;
		}
		else
		{
			t0 = G->vr_kd_getup_shoves == (before + 1.0f) &&
			     ((G->vr_kd_getup_shove_how == 1.0f) || (G->vr_kd_getup_shove_how == 2.0f));
			bi::sprintf (QS ("a one-hand shove late in its rise lands (%s)"),
			             G->vr_kd_getup_shove_how == 2.0f ? QS ("a balance step").id () : QS ("back down").id ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			G->vr_r18_state = 44.0f;
		}
		G->vr_r18_frames = 0.0f;
		return;
	}
	if (G->vr_r18_state == 44.0f)
	{
		bi::cvar_set (QS ("vr_ragdoll_active_getup"), QS ("0"));
		G->vr_r18_b = qc::VR_WPT_SpawnKind (p, qk::VR_AM_GRUNT, WID_SHOTGUN, 60.0f, 110.0f, 0.0f);
		G->vr_r18_state = 45.0f;
		G->vr_r18_frames = 0.0f;
		return;
	}
	if ((G->vr_r18_state == 45.0f) && (G->vr_r18_frames >= 3.0f))
	{
		qc::VR_Knockdown_Start (G->vr_r18_b);
		G->vr_r18_b.set (&qfields::vr_kd_until, G->time + 0.5f);
		G->vr_r18_state = 46.0f;
		return;
	}
	if (G->vr_r18_state == 46.0f)
	{
		if (E (G->vr_r18_b)->vr_knockdown != 2.0f)
		{
			return;
		}
		qc::VR_R18_Shove (p, G->vr_r18_b, -1.0f, 1.0f);
		t0 = G->vr_kd_getup_shove_how == 3.0f && E (G->vr_r18_b)->vr_knockdown == 1.0f;
		if (QI (t0))
		{
			bi::isragdoll (G->vr_r18_b);
		}
		t0 = t0 && F (OFS_RETURN);
		bi::sprintf (QS ("a shove on one rising through its get-up's frames: down again (how %g, knockdown %g)"),
		             G->vr_kd_getup_shove_how,
		             E (G->vr_r18_b)->vr_knockdown);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_r18_state = 49.0f;
	}
	if (G->vr_r18_state == 49.0f)
	{
		bi::cvar_set (QS ("vr_ragdoll_active_getup"), Str (QI (bi::ftos (G->vr_r18_old).bits ())));
		qc::VR_Test_Verdict ();
		G->vr_r18_state = 0.0f;
	}
}

// vr_rag1108_test.qc:410
void VR_Rag1108_TestFrame ()
{
	QCPP_FN (VR_Rag1108_TestFrame);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	if (G->vr_r18_state == 0.0f)
	{
		float request = qbi::cvar_hget (G->cvarh_vr_rag1108_test);
		if (!QI (request))
		{
			return;
		}
		bi::cvar_set (QS ("vr_rag1108_test"), QS ("0"));
		if (request == 1.0f)
		{
			qc::VR_R18_RemoveBegin (Ent (p));
		}
		if (request == 2.0f)
		{
			qc::VR_R18_TankBegin (Ent (p));
		}
		if (request == 6.0f)
		{
			qc::VR_R18_OgreFitBegin (Ent (p));
		}
		if (request == 3.0f)
		{
			qc::VR_R18_GibBegin (Ent (p));
		}
		if (request == 4.0f)
		{
			G->vr_r18_late = 60.0f;
			qc::VR_R18_ShoveBegin (Ent (p));
		}
		if (request == 5.0f)
		{
			// (nearly up: its balance step)
			G->vr_r18_late = 130.0f;
			qc::VR_R18_ShoveBegin (Ent (p));
		}
		return;
	}
	if ((G->vr_r18_state >= 10.0f) && (G->vr_r18_state < 20.0f))
	{
		qc::VR_R18_RemoveFrame (Ent (p));
		return;
	}
	if ((G->vr_r18_state >= 20.0f) && (G->vr_r18_state < 30.0f))
	{
		qc::VR_R18_TankFrame (Ent (p));
		return;
	}
	if (G->vr_r18_state >= 50.0f)
	{
		qc::VR_R18_OgreFitFrame (Ent (p));
		return;
	}
	if ((G->vr_r18_state >= 30.0f) && (G->vr_r18_state < 40.0f))
	{
		qc::VR_R18_GibFrame (Ent (p));
		return;
	}
	if ((G->vr_r18_state >= 40.0f) && (G->vr_r18_state < 50.0f))
	{
		qc::VR_R18_ShoveFrame (Ent (p));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
