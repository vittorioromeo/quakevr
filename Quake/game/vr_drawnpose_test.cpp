// vr_drawnpose_test.cpp -- the game code of QuakeC's vr_drawnpose_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_drawnpose_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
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
	// if(k == 0) { return WID_NAILPISTOL; }
	if (k == 0.0f)
	{
		return 29.0f;
	}
	// if(k == 1) { return WID_SHOTGUN; }
	if (k == 1.0f)
	{
		return 4.0f;
	}
	// return WID_ROCKET_LAUNCHER;
	return 10.0f;
}

// vr_drawnpose_test.qc:26
void VR_DPT_Measure (Ent g_, game::Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DPT_Measure);
	float ang, len, grip, ternary_77523, want, ternary_77529, t0, t1, t6;
	int p, wn, ternary, ternary_77504, pk;
	glm::vec3 dfw, dat, ax, size, hv, src, at, v0;
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// string wn = sprintf("drawnpose %s %s", VR_DPT_Wid(vr_dpt_k) == WID_NAILPISTOL ? "nail pistol" :
	t0 = qc::VR_DPT_Wid (G->vr_dpt_k) == 29.0f;
	if (QI (t0))
	{
		ternary = qstr::nail_pistol.id ();
		// VR_DPT_Wid(vr_dpt_k) == WID_SHOTGUN ? "shotgun" : "rocket launcher", what);
	}
	else
	{
		t0 = qc::VR_DPT_Wid (G->vr_dpt_k) == 4.0f;
		if (QI (t0))
		{
			ternary_77504 = qstr::shotgun.id ();
		}
		else
		{
			ternary_77504 = qstr::rocket_launcher.id ();
		}
		ternary = ternary_77504;
	}
	wn = bi::sprintf (qstr::drawnpose_s_s, ternary, what).id ();
	// if(!p)
	if (!p)
	{
		// VR_AGT_Check(sprintf("%s: it holds its weapon", wn), FALSE);
		F (OFS_PARM0) = bi::sprintf (qstr::s_it_holds_its_weapon, wn).bits ();
		F (OFS_PARM1) = G->cVR_OffHand;
		QCPP_CALL (743462, 2, qct::VR_AGT_Check);
		// return;
		return;
	}
	// vector dfw = weapondrawnpose(p, 0, 31);
	dfw = bi::weapondrawnpose (Ent (p), 0.0f, 31.0f);
	// vector dat = weapondrawnpose(p, 0, 30);
	dat = bi::weapondrawnpose (Ent (p), 0.0f, 30.0f);
	// VR_AGT_Check(sprintf("%s: its weapon drawn lately", wn), dfw != '0 0 0');
	bi::sprintf (qstr::s_its_weapon_drawn_lately, wn);
	qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float (qvne (dfw, glm::vec3 (0.0f, 0.0f, 0.0f))));
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (Ent (p));
	// vector ax = normalize(vr_ag_wb - vr_ag_wa);
	ax = qbi::normalize (G->vr_ag_wb - G->vr_ag_wa);
	// float ang = vlen(ax - normalize(dfw)) * 57.29578; // (degrees: the chord, the angle's to a hundredth below 10)
	ang = qbi::vlen (ax - qbi::normalize (dfw)) * 57.2957802f;
	// vector size = weapondrawnpose(p, 0, 35);
	size = bi::weapondrawnpose (Ent (p), 0.0f, 35.0f);
	// float len = vlen(vr_ag_wb - vr_ag_wa);
	len = qbi::vlen (G->vr_ag_wb - G->vr_ag_wa);
	// VR_AGS_HandLine(g, p);
	qc::VR_AGS_HandLine (g_, Ent (p));
	// float grip = vlen(vr_ags_ha - dat);
	grip = qbi::vlen (G->vr_ags_ha - dat);
	// wn, grip, ang, vlen(p.origin - dat)), grip < 2 && ang < 3);
	F (OFS_RETURN) = qbi::vlen (E (p)->origin - dat);
	bi::sprintf (qstr::s_volume_grip_2f_units_off, wn, grip, ang, F (OFS_RETURN));
	t6 = ang < 3.0f;
	// (2 units; 3 while it falls: the falling check is 0.15 s into a topple, the ragdoll's weapon moving, and the drawn
	// pose trails the server's by that motion (the grip is exactly the server's weapon's distance from it; lying still,
	// 0.3): the rocket launcher's 1.65 on Dec 1, 2.05 since the livelier ragdoll arms (ragfire2/3); redsuite-b
	// 2026-12-02.)
	qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))),
	                  float ((grip < (what.id () == qstr::falling.id () ? 3.0f : 2.0f)) && t6));
	// VR_AGT_Check(sprintf("%s: volume %.1f long x %.1f radius, the model %.1f long", wn, len, vr_ag_wr, size_y),
	bi::sprintf (qstr::s_volume_1f_long_x_1f, wn, len, G->vr_ag_wr, size.y);
	// size_y > 1 && fabs(len - size_y) <= 0.1 * size_y);
	t0 = size.y > 1.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t6 = qbi::fabs (len - size.y) <= (0.100000001f * size.y);
	}
	qc::VR_AGT_Check (game::Str (QI (t1)), float (t0 && t6));
	// if(isragdoll(g))
	t0 = bi::isragdoll (g_) != 0.0f;
	if (QI (t0))
	{
		// vector hv = weapondrawnpose(g, p.vr_ag_left ? 1 : 0, 36);
		if (E (p)->vr_ag_left != 0.0f)
		{
			ternary_77523 = 1.0f;
		}
		else
		{
			ternary_77523 = 0.0f;
		}
		hv = bi::weapondrawnpose (g_, ternary_77523, 36.0f);
		// VR_AGT_Check(sprintf("%s: its weapon rides limb %g, the hand holding it %g", wn, p.vr_ag_rb - 1, hv_x),
		bi::sprintf (qstr::s_its_weapon_rides_limb_g, wn, E (p)->vr_ag_rb - 1.0f, hv.x);
		// hv_x >= 0 && p.vr_ag_rb - 1 == hv_x);
		t0 = hv.x >= 0.0f;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t6 = (E (p)->vr_ag_rb - 1.0f) == hv.x;
		}
		qc::VR_AGT_Check (game::Str (QI (t1)), float (t0 && t6));
	}
	// entity pk = g.vr_wp_pack;
	pk = E (g_)->vr_wp_pack.ofs ();
	// if(pk)
	if (pk)
	{
		// vector src = limbpiece(g, 0, 26);
		src = bi::limbpiece (g_, 0.0f, 26.0f);
		// float want = isragdoll(g) ? 1 : 2;
		t0 = bi::isragdoll (g_) != 0.0f;
		if (QI (t0))
		{
			ternary_77529 = 1.0f;
		}
		else
		{
			ternary_77529 = 2.0f;
		}
		want = ternary_77529;
		// vector at = limbpiece(g, 0, 20);
		at = bi::limbpiece (g_, 0.0f, 20.0f);
		// wn, src_y, src_x, want, vlen(pk.origin - at), vlen(limbpiece(g, 0, 22) - limbpiece(g, 0, 25))),
		t0 = qbi::vlen (E (pk)->origin - at);
		v0 = bi::limbpiece (g_, 0.0f, 22.0f);
		F (OFS_RETURN) = qbi::vlen (v0 - bi::limbpiece (g_, 0.0f, 25.0f));
		bi::sprintf (qstr::s_pack_on_chest_bone_g, wn, src.y, src.x, want, t0, F (OFS_RETURN));
		// src_x == want && vlen(pk.origin - at) < 3);
		t0 = src.x == want;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t6 = qbi::vlen (E (pk)->origin - at) < 3.0f;
		}
		qc::VR_AGT_Check (game::Str (QI (t1)), float (t0 && t6));
	}
	// };
}

// vr_drawnpose_test.qc:69
float VR_DPT_Pellet (Ent g_, float along)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DPT_Pellet);
	float n;
	int p;
	glm::vec3 ax, q, side, v0;
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (Ent (p));
	// vector ax = normalize(vr_ag_wb - vr_ag_wa);
	ax = qbi::normalize (G->vr_ag_wb - G->vr_ag_wa);
	// vector q = vr_ag_wa + (vr_ag_wb - vr_ag_wa) * along;
	q = G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * along);
	// if(along > 1)
	if (along > 1.0f)
	{
		// q = vr_ag_wb + (vr_ag_wb - vr_ag_wa) * (along - 1); // (`along` past 1 is still a share of the line, not units)
		q = G->vr_ag_wb + ((G->vr_ag_wb - G->vr_ag_wa) * (along - 1.0f));
	}
	// vector side = normalize([ax_y, -ax_x, 0]);
	v0.x = ax.y;
	v0.y = 0.0f - ax.x;
	v0.z = 0.0f;
	side = qbi::normalize (v0);
	// if(side == '0 0 0')
	if (qveq (side, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// side = '0 1 0';
		side = glm::vec3 (0.0f, 1.0f, 0.0f);
	}
	// float n = vr_ags_hits_w + vr_ags_hits_h;
	n = G->vr_ags_hits_w + G->vr_ags_hits_h;
	// VR_AGS_Shot(vr_agt_player, q - side * 40, q + side * 40, side, 1, QVR_AGS_PELLET);
	qc::VR_AGS_Shot (G->vr_agt_player, q - (side * 40.0f), q + (side * 40.0f), side, 1.0f, G->cVR_OffHand);
	// return vr_ags_hits_w + vr_ags_hits_h > n;
	return (G->vr_ags_hits_w + G->vr_ags_hits_h) > n;
}

// vr_drawnpose_test.qc:89
void VR_DPT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DPT_Frame);
	float t, ternary, t0;
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	int pl, g_;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float t = time - vr_dpt_t0;
	t = G->time - G->vr_dpt_t0;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// pl.flags = pl.flags | FL_NOTARGET;
		Ent (pl).set (&qfields::flags, (float)((int)E (pl)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_dpt_k = 0;
		G->vr_dpt_k = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// vr_agt_grunt = g = VR_AGT_Spawn(VR_DPT_Wid(vr_dpt_k), 60);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (qc::VR_DPT_Wid (G->vr_dpt_k), 60.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// g.health = 400;
		Ent (g_).set (&qfields::health, 400.0f);
		// vr_dpt_t0 = time;
		G->vr_dpt_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(t < 0.4)
		if (t < 0.400000006f)
		{
			// return; // (its arms posed and drawn)
			return;
		}
		// VR_DPT_Measure(g, "standing");
		qc::VR_DPT_Measure (Ent (g_), qstr::standing);
		// if(VR_DPT_Wid(vr_dpt_k) == WID_NAILPISTOL && g.vr_ag_prop)
		t0 = qc::VR_DPT_Wid (G->vr_dpt_k) == 29.0f;
		if (t0 && E (g_)->vr_ag_prop.bits ())
		{
			// VR_AGT_Check("drawnpose nail pistol: a pellet 3 units past its front end not counted", !VR_DPT_Pellet(g, 1 + 3 / max(1, vlen(vr_ag_wb - vr_ag_wa))));
			t0 = 3.0f / qbi::max_ (1.0f, qbi::vlen (G->vr_ag_wb - G->vr_ag_wa));
			t0 = !qc::VR_DPT_Pellet (Ent (g_), 1.0f + t0);
			qc::VR_AGT_Check (qstr::drawnpose_nail_pistol_a_pellet_3, t0);
			// VR_AGT_Check("drawnpose nail pistol: a pellet across its middle counted", VR_DPT_Pellet(g, 0.5));
			qc::VR_AGT_Check (qstr::drawnpose_nail_pistol_a_pellet_across, qc::VR_DPT_Pellet (Ent (g_), 0.5f));
		}
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// VR_Knockdown_Start(g);
		qc::VR_Knockdown_Start (Ent (g_));
		// ragdollshovetopple(g, v_forward * -1, 1, FALSE, 40);
		bi::ragdollshovetopple (Ent (g_), G->v_forward * -1.0f, 1.0f, G->cVR_OffHand, 40.0f);
		// vr_dpt_t0 = time;
		G->vr_dpt_t0 = G->time;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(!isragdoll(g) && t < 1)
		t0 = !bi::isragdoll (Ent (g_));
		if (t0 && (t < 1.0f))
		{
			// return;
			return;
		}
		// if(t < 0.15)
		if (t < 0.150000006f)
		{
			// return; // (a few frames into its fall)
			return;
		}
		// VR_AGT_Check("drawnpose: toppled (a ragdoll)", isragdoll(g));
		bi::isragdoll (Ent (g_));
		qc::VR_AGT_Check (qstr::drawnpose_toppled_a_ragdoll, F (OFS_RETURN));
		// VR_DPT_Measure(g, "falling");
		qc::VR_DPT_Measure (Ent (g_), qstr::falling);
		// vr_dpt_t0 = time;
		G->vr_dpt_t0 = G->time;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// if(t < 1.2 && vlen(g.velocity) > 5)
		t0 = t < 1.20000005f;
		if (QI (t0))
		{
			t1 = QI (qbi::vlen (E (g_)->velocity) > 5.0f);
		}
		if (t0 && QF (t1))
		{
			// return; // (lying: down and still, or its give-up)
			return;
		}
		// if(t < 0.6)
		if (t < 0.600000024f)
		{
			// return;
			return;
		}
		// VR_DPT_Measure(g, "lying");
		qc::VR_DPT_Measure (Ent (g_), qstr::lying);
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// vr_dpt_k = vr_dpt_k + 1;
		G->vr_dpt_k = G->vr_dpt_k + 1.0f;
		// vr_agt_step = vr_dpt_k < 3 ? 1 : 5;
		if (G->vr_dpt_k < 3.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 5.0f;
		}
		G->vr_agt_step = ternary;
		// return;
		return;
	}
	// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
	t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (pl).set (&qfields::flags, t0);
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DPT_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DPT_Wid (F (OFS_PARM0));
}
void VR_DPT_Measure ()
{
	float* const qg = qcvm->globals;
	qc::VR_DPT_Measure (Ent (I (OFS_PARM0)), game::Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_DPT_Pellet ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DPT_Pellet (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_DPT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DPT_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
