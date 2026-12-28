// vr_drawnpose_test.cpp -- the game code of QuakeC's vr_drawnpose_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_drawnpose_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DPT_Wid = 21264;
constexpr int VR_DPT_Measure = 21265;
constexpr int VR_DPT_Pellet = 21266;
constexpr int VR_DPT_Frame = 21267;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm drawnpose_nail_pistol_a_pellet_3 {73894}; // "drawnpose nail pistol: a pellet 3 units past its front en..."
constexpr game::StrImm drawnpose_nail_pistol_a_pellet_across {73895}; // "drawnpose nail pistol: a pellet across its middle counted"
constexpr game::StrImm drawnpose_s_s {73887}; // "drawnpose %s %s"
constexpr game::StrImm drawnpose_toppled_a_ragdoll {73896}; // "drawnpose: toppled (a ragdoll)"
constexpr game::StrImm falling {56575}; // "falling"
constexpr game::StrImm lying {58570}; // "lying"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm nail_pistol {72223}; // "nail pistol"
constexpr game::StrImm rocket_launcher {72231}; // "rocket launcher"
constexpr game::StrImm s_it_holds_its_weapon {73888}; // "%s: it holds its weapon"
constexpr game::StrImm s_its_weapon_drawn_lately {73889}; // "%s: its weapon drawn lately"
constexpr game::StrImm s_its_weapon_rides_limb_g {73892}; // "%s: its weapon rides limb %g, the hand holding it %g"
constexpr game::StrImm s_pack_on_chest_bone_g {73893}; // "%s: pack on chest bone %g as drawn (%g, want %g), its ent..."
constexpr game::StrImm s_volume_1f_long_x_1f {73891}; // "%s: volume %.1f long x %.1f radius, the model %.1f long"
constexpr game::StrImm s_volume_grip_2f_units_off {73890}; // "%s: volume grip %.2f units off the drawn weapon, axis %.2..."
constexpr game::StrImm shotgun {58864}; // "shotgun"
constexpr game::StrImm standing {58499}; // "standing"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_drawnpose_test.qc:18
float VR_DPT_Wid (float k)
{
	const FnFrame frame (fnum::VR_DPT_Wid);
	if (k == 0.0f)
	{
		return WID_NAILPISTOL;
	}
	if (k == 1.0f)
	{
		return WID_SHOTGUN;
	}
	return WID_ROCKET_LAUNCHER;
}

// vr_drawnpose_test.qc:26
void VR_DPT_Measure (Ent g_, game::Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DPT_Measure);
	int p = E (g_)->vr_ag_prop.ofs ();
	int ternary = qc::VR_DPT_Wid (G->vr_dpt_k) == WID_NAILPISTOL
	                  ? qstr::nail_pistol.id ()
	                  : (qc::VR_DPT_Wid (G->vr_dpt_k) == WID_SHOTGUN ? qstr::shotgun.id () : qstr::rocket_launcher.id ());
	int wn = bi::sprintf (qstr::drawnpose_s_s, ternary, what).id ();
	if (!p)
	{
		F (OFS_PARM0) = bi::sprintf (qstr::s_it_holds_its_weapon, wn).bits ();
		F (OFS_PARM1) = 0.0f;
		QCPP_CALL (743462, 2, game::entry<qc::VR_AGT_Check>);
		return;
	}
	glm::vec3 dfw = bi::weapondrawnpose (Ent (p), 0.0f, 31.0f);
	glm::vec3 dat = bi::weapondrawnpose (Ent (p), 0.0f, 30.0f);
	bi::sprintf (qstr::s_its_weapon_drawn_lately, wn);
	qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float (qvne (dfw, glm::vec3 (0.0f, 0.0f, 0.0f))));
	qc::VR_AG_WeaponLine (Ent (p));
	glm::vec3 ax = qbi::normalize (G->vr_ag_wb - G->vr_ag_wa);
	// (degrees: the chord, the angle's to a hundredth below 10)
	float ang = qbi::vlen (ax - qbi::normalize (dfw)) * 57.2957802f;
	glm::vec3 size = bi::weapondrawnpose (Ent (p), 0.0f, 35.0f);
	float len = qbi::vlen (G->vr_ag_wb - G->vr_ag_wa);
	qc::VR_AGS_HandLine (g_, Ent (p));
	float grip = qbi::vlen (G->vr_ags_ha - dat);
	F (OFS_RETURN) = qbi::vlen (E (p)->origin - dat);
	bi::sprintf (qstr::s_volume_grip_2f_units_off, wn, grip, ang, F (OFS_RETURN));
	float t6 = ang < 3.0f;
	// (2 units; 3 while it falls: the falling check is 0.15 s into a topple, the ragdoll's weapon moving, and the drawn
	// pose trails the server's by that motion (the grip is exactly the server's weapon's distance from it; lying still,
	// 0.3): the rocket launcher's 1.65 on Dec 1, 2.05 since the livelier ragdoll arms (ragfire2/3); redsuite-b
	// 2026-12-02.)
	qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))),
	                  float ((grip < (what.id () == qstr::falling.id () ? 3.0f : 2.0f)) && t6));
	bi::sprintf (qstr::s_volume_1f_long_x_1f, wn, len, G->vr_ag_wr, size.y);
	float t0 = size.y > 1.0f;
	float t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t6 = qbi::fabs (len - size.y) <= (0.100000001f * size.y);
	}
	qc::VR_AGT_Check (game::Str (QI (t1)), float (t0 && t6));
	if (bi::isragdoll (g_) != 0.0f)
	{
		glm::vec3 hv = bi::weapondrawnpose (g_, E (p)->vr_ag_left != 0.0f ? 1.0f : 0.0f, 36.0f);
		bi::sprintf (qstr::s_its_weapon_rides_limb_g, wn, E (p)->vr_ag_rb - 1.0f, hv.x);
		t0 = hv.x >= 0.0f;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t6 = (E (p)->vr_ag_rb - 1.0f) == hv.x;
		}
		qc::VR_AGT_Check (game::Str (QI (t1)), float (t0 && t6));
	}
	int pk = E (g_)->vr_wp_pack.ofs ();
	if (pk)
	{
		glm::vec3 src = bi::limbpiece (g_, 0.0f, 26.0f);
		float want = bi::isragdoll (g_) != 0.0f ? 1.0f : 2.0f;
		glm::vec3 at = bi::limbpiece (g_, 0.0f, 20.0f);
		t0 = qbi::vlen (E (pk)->origin - at);
		glm::vec3 v0 = bi::limbpiece (g_, 0.0f, 22.0f);
		F (OFS_RETURN) = qbi::vlen (v0 - bi::limbpiece (g_, 0.0f, 25.0f));
		bi::sprintf (qstr::s_pack_on_chest_bone_g, wn, src.y, src.x, want, t0, F (OFS_RETURN));
		t0 = src.x == want;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t6 = qbi::vlen (E (pk)->origin - at) < 3.0f;
		}
		qc::VR_AGT_Check (game::Str (QI (t1)), float (t0 && t6));
	}
}

// vr_drawnpose_test.qc:69
float VR_DPT_Pellet (Ent g_, float along)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DPT_Pellet);
	glm::vec3 v0;
	int p = E (g_)->vr_ag_prop.ofs ();
	qc::VR_AG_WeaponLine (Ent (p));
	glm::vec3 ax = qbi::normalize (G->vr_ag_wb - G->vr_ag_wa);
	glm::vec3 q = G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * along);
	if (along > 1.0f)
	{
		// (`along` past 1 is still a share of the line, not units)
		q = G->vr_ag_wb + ((G->vr_ag_wb - G->vr_ag_wa) * (along - 1.0f));
	}
	v0.x = ax.y;
	v0.y = 0.0f - ax.x;
	v0.z = 0.0f;
	glm::vec3 side = qbi::normalize (v0);
	if (qveq (side, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		side = glm::vec3 (0.0f, 1.0f, 0.0f);
	}
	float n = G->vr_ags_hits_w + G->vr_ags_hits_h;
	qc::VR_AGS_Shot (G->vr_agt_player, q - (side * 40.0f), q + (side * 40.0f), side, 1.0f, qk::QVR_AGS_PELLET);
	return (G->vr_ags_hits_w + G->vr_ags_hits_h) > n;
}

// vr_drawnpose_test.qc:89
void VR_DPT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DPT_Frame);
	int pl = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float t = G->time - G->vr_dpt_t0;
	if (G->vr_agt_step == 0.0f)
	{
		Ent (pl).set (&qfields::flags, (float)((int)E (pl)->flags | (int)qk::FL_NOTARGET));
		G->vr_dpt_k = 0.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		int t90 = qc::VR_AGT_Spawn (qc::VR_DPT_Wid (G->vr_dpt_k), 60.0f).ofs ();
		g_ = t90;
		G->vr_agt_grunt = Ent (t90);
		Ent (g_).set (&qfields::health, 400.0f);
		G->vr_dpt_t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		if (t < 0.400000006f)
		{
			// (its arms posed and drawn)
			return;
		}
		qc::VR_DPT_Measure (Ent (g_), qstr::standing);
		if ((qc::VR_DPT_Wid (G->vr_dpt_k) == WID_NAILPISTOL) && E (g_)->vr_ag_prop.bits ())
		{
			float t0 = 3.0f / qbi::max_ (1.0f, qbi::vlen (G->vr_ag_wb - G->vr_ag_wa));
			qc::VR_AGT_Check (qstr::drawnpose_nail_pistol_a_pellet_3, !qc::VR_DPT_Pellet (Ent (g_), 1.0f + t0));
			qc::VR_AGT_Check (qstr::drawnpose_nail_pistol_a_pellet_across, qc::VR_DPT_Pellet (Ent (g_), 0.5f));
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		qc::VR_Knockdown_Start (Ent (g_));
		bi::ragdollshovetopple (Ent (g_), G->v_forward * -1.0f, 1.0f, 0.0f, 40.0f);
		G->vr_dpt_t0 = G->time;
		G->vr_agt_step = 3.0f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		if (!bi::isragdoll (Ent (g_)) && (t < 1.0f))
		{
			return;
		}
		if (t < 0.150000006f)
		{
			// (a few frames into its fall)
			return;
		}
		bi::isragdoll (Ent (g_));
		qc::VR_AGT_Check (qstr::drawnpose_toppled_a_ragdoll, F (OFS_RETURN));
		qc::VR_DPT_Measure (Ent (g_), qstr::falling);
		G->vr_dpt_t0 = G->time;
		G->vr_agt_step = 4.0f;
		return;
	}
	if (G->vr_agt_step == 4.0f)
	{
		if ((t < 1.20000005f) && (qbi::vlen (E (g_)->velocity) > 5.0f))
		{
			// (lying: down and still, or its give-up)
			return;
		}
		if (t < 0.600000024f)
		{
			return;
		}
		qc::VR_DPT_Measure (Ent (g_), qstr::lying);
		qc::VR_AGT_Remove (Ent (g_));
		G->vr_agt_grunt = G->world;
		G->vr_dpt_k = G->vr_dpt_k + 1.0f;
		G->vr_agt_step = G->vr_dpt_k < 3.0f ? 1.0f : 5.0f;
		return;
	}
	Ent (pl).set (&qfields::flags, E (pl)->flags - (float)((int)E (pl)->flags & (int)qk::FL_NOTARGET));
	G->vr_agt_step = 0.0f;
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
