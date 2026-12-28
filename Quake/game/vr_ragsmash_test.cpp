// vr_ragsmash_test.cpp -- the game code of QuakeC's vr_ragsmash_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_melee.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_ragsmash_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RST_Settled = 20865;
constexpr int VR_RST_FindWall = 20866;
constexpr int VR_RST_Fling = 20867;
constexpr int VR_RST_Finish = 20868;
constexpr int VR_RST_Begin = 20869;
constexpr int VR_RWG_Variant = 20870;
constexpr int VR_RWG_Var = 20871;
constexpr int VR_RWG_SetVariant = 20872;
constexpr int VR_RWG_Spawn = 20873;
constexpr int VR_RWG_Begin = 20874;
constexpr int VR_RWG_Finish = 20875;
constexpr int VR_RWG_Frame = 20876;
constexpr int VR_RagSmash_TestFrame = 20877;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_ragsmash_test.qc:28
float VR_RST_Settled ()
{
	QCPP_FN (VR_RST_Settled);
	float ternary;
	glm::vec3 at = (E (G->vr_rst_g)->absmin + E (G->vr_rst_g)->absmax) * 0.5f;
	float moved = qbi::vlen (at - G->vr_rst_last);
	G->vr_rst_last = at;
	// (a corpse's twitches: its box a few tenths a frame)
	if (moved < 0.600000024f)
	{
		ternary = G->vr_rst_still + 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_rst_still = ternary;
	return bi::isragdoll (G->vr_rst_g) && (G->vr_rst_still >= 36.0f);
}

// vr_ragsmash_test.qc:39
float VR_RST_FindWall ()
{
	QCPP_FN (VR_RST_FindWall);
	float ternary;
	glm::vec3 from = (E (G->vr_rst_g)->absmin + E (G->vr_rst_g)->absmax) * 0.5f;
	float near_ = 2.0f;
	float k = 0.0f;
	while (frame.turn () && (k < 8.0f))
	{
		bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * k) * 45.0f);
		bi::traceline (from, from + (G->v_forward * 256.0f), 1.0f, G->vr_rst_g);
		if (G->trace_fraction < near_ && qbi::fabs (G->trace_plane_normal.z) < 0.300000012f)
		{
			near_ = G->trace_fraction;
			G->vr_rst_way = G->v_forward;
			G->vr_rst_wall = G->trace_endpos;
			G->vr_rst_wn = G->trace_plane_normal;
		}
		k = k + 1.0f;
	}
	if (near_ > 1.0f)
	{
		ternary = 1000.0f;
		return ternary;
	}
	ternary = near_ * 256.0f;
	return ternary;
}

// vr_ragsmash_test.qc:59
void VR_RST_Fling (float xSpeed, float xUp)
{
	QCPP_FN (VR_RST_Fling);
	float u = qc::VRMetersToUnits ();
	G->vr_rst_g.set (&qfields::velocity, ((G->vr_rst_way * xSpeed) * u) + ((glm::vec3 (0.0f, 0.0f, 1.0f) * xUp) * u));
	bi::find (G->world, fld::classname, QS ("player"));
	G->vr_rst_g.set (&qfields::vr_rag_letgo, Ent (I (OFS_RETURN)));
	G->vr_rst_g.set (&qfields::vr_rag_letgo_hand, 0.0f);
	G->vr_rst_g.set (&qfields::vr_rag_letgo_time, G->time);
	G->vr_rst_s0 = G->vr_rsmash_sounds;
	G->vr_rst_b0 = G->vr_rsmash_bloods;
	G->vr_rst_k0 = G->vr_rsmash_strikes;
	G->vr_rsmash_fastest = 0.0f;
	G->vr_rst_first = -1.0f;
	G->vr_rst_still = 0.0f;
	G->vr_rst_frames = 0.0f;
	qc::VR_Test_Print (Str (QI (bi::sprintf (QS ("ragsmash: flung at the wall at %g m/s (and %g up) from %v\n"),
	                                         xSpeed,
	                                         xUp,
	                                         (E (G->vr_rst_g)->absmin + E (G->vr_rst_g)->absmax) * 0.5f)
	                                .bits ())));
}

// vr_ragsmash_test.qc:77
void VR_RST_Finish ()
{
	QCPP_FN (VR_RST_Finish);
	bi::cvar_set (QS ("vr_knockdown_debug"), Str (QI (bi::ftos (G->vr_rst_old_debug).bits ())));
	G->vr_rimp_test = 0.0f;
	G->vr_rst_state = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_ragsmash_test.qc:85
void VR_RST_Begin (Ent p)
{
	QCPP_FN (VR_RST_Begin);
	qc::VR_Test_Begin (QS ("ragsmash"));
	G->vr_rst_old_debug = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	// (2: the engine's every strike too)
	bi::cvar_set (QS ("vr_knockdown_debug"), Str (QI (bi::ftos (qbi::max_ (1.0f, G->vr_rst_old_debug)).bits ())));
	G->vr_rimp_test = 1.0f;
	bi::makevectors (E (p)->angles);
	glm::vec3 fw = G->v_forward;
	fw.z = 0.0f;
	fw = qbi::normalize (fw);
	glm::vec3 v0 = E (p)->origin + (fw * 128.0f);
	G->vr_rst_g = qc::VR_Test_Spawn (p, 0.0f, v0, bi::vectoyaw (fw * -1.0f));
	if (G->vr_rst_g == G->world)
	{
		qc::VR_Test_Check (0.0f, QS ("a grunt spawned"));
		qc::VR_RST_Finish ();
		return;
	}
	G->vr_rst_state = 1.0f;
	G->vr_rst_frames = 0.0f;
	G->vr_rst_still = 0.0f;
}

// vr_ragsmash_test.qc:141
Str VR_RWG_Variant (float v)
{
	QCPP_FN (VR_RWG_Variant);
	int ternary, ternary_77501, ternary_77502;
	if (v == 0.0f)
	{
		ternary = QS ("all on").id ();
		return Str (ternary);
	}
	if (v == 1.0f)
	{
		ternary_77501 = QS ("active ragdoll off").id ();
	}
	else
	{
		if (v == 2.0f)
		{
			ternary_77502 = QS ("wiggle off").id ();
		}
		else
		{
			ternary_77502 = QS ("all on, open floor").id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_ragsmash_test.qc:144
float VR_RWG_Var ()
{
	QCPP_FN (VR_RWG_Var);
	// float() VR_RWG_Var = { return floor(vr_rwg_trial / 3) - 4 * floor(vr_rwg_trial / 12); };
	return qbi::floor (G->vr_rwg_trial / 3.0f) - (4.0f * qbi::floor (G->vr_rwg_trial / 12.0f));
}

// vr_ragsmash_test.qc:147
void VR_RWG_SetVariant (float v)
{
	QCPP_FN (VR_RWG_SetVariant);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	if (v == 1.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = G->vr_rwg_keep_active;
	}
	bi::cvar_set (QS ("vr_ragdoll_active"), Str (QI (bi::ftos (ternary).bits ())));
	if (v == 1.0f)
	{
		ternary_77501 = 0.0f;
	}
	else
	{
		ternary_77501 = G->vr_rwg_keep_stagger;
	}
	bi::cvar_set (QS ("vr_ragdoll_active_stagger"), Str (QI (bi::ftos (ternary_77501).bits ())));
	if (v == 1.0f)
	{
		ternary_77502 = 0.0f;
	}
	else
	{
		ternary_77502 = G->vr_rwg_keep_getup;
	}
	bi::cvar_set (QS ("vr_ragdoll_active_getup"), Str (QI (bi::ftos (ternary_77502).bits ())));
	if (v == 1.0f)
	{
		ternary_77503 = 0.0f;
	}
	else
	{
		ternary_77503 = G->vr_rwg_keep_env;
	}
	bi::cvar_set (QS ("vr_ragdoll_active_env"), Str (QI (bi::ftos (ternary_77503).bits ())));
	if (v == 2.0f)
	{
		ternary_77504 = 0.0f;
	}
	else
	{
		ternary_77504 = G->vr_rwg_keep_wiggle;
	}
	bi::cvar_set (QS ("vr_knockdown_wiggle"), Str (QI (bi::ftos (ternary_77504).bits ())));
}

// vr_ragsmash_test.qc:156
void VR_RWG_Spawn (Ent p)
{
	QCPP_FN (VR_RWG_Spawn);
	float ternary;
	// (the dispenser's: 0 a grunt, 7 a dog)
	if (G->vr_rwg_trial >= 12.0f)
	{
		ternary = 7.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	float kind = ternary;
	qc::VR_RWG_SetVariant (qc::VR_RWG_Var ());
	G->vr_rwg_g = qc::VR_Test_Spawn (p, kind, G->vr_rwg_spot, bi::vectoyaw (E (p)->origin - G->vr_rwg_spot));
	G->vr_rwg_state = 1.0f;
	G->vr_rwg_frames = 0.0f;
}

// vr_ragsmash_test.qc:165
void VR_RWG_Begin (Ent p, float xFirst)
{
	QCPP_FN (VR_RWG_Begin);
	qc::VR_Test_Begin (QS ("wallglue"));
	G->vr_rwg_keep_active = qbi::cvar_hget (G->cvarh_vr_ragdoll_active);
	G->vr_rwg_keep_stagger = qbi::cvar_hget (G->cvarh_vr_ragdoll_active_stagger);
	G->vr_rwg_keep_getup = qbi::cvar_hget (G->cvarh_vr_ragdoll_active_getup);
	G->vr_rwg_keep_env = qbi::cvar_hget (G->cvarh_vr_ragdoll_active_env);
	G->vr_rwg_keep_wiggle = qbi::cvar_hget (G->cvarh_vr_knockdown_wiggle);
	G->vr_rwg_keep_chance = qbi::cvar_hget (G->cvarh_vr_knockdown_chance);
	// (every shove a knockdown, or the active stagger's fall)
	bi::cvar_set (QS ("vr_knockdown_chance"), QS ("100"));
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
		game::ref (G->vr_rwg_sum_rag, i) = 0.0f;
		game::ref (G->vr_rwg_sum_wall, i) = 0.0f;
		game::ref (G->vr_rwg_sum_prop, i) = 0.0f;
		game::ref (G->vr_rwg_sum_most, i) = 0.0f;
		game::ref (G->vr_rwg_sum_kd, i) = 0.0f;
		game::ref (G->vr_rwg_sum_h, i) = 0.0f;
		game::ref (G->vr_rwg_sum_n, i) = 0.0f;
		i = i + 1.0f;
	}
	bi::makevectors (E (p)->angles);
	glm::vec3 fw = G->v_forward;
	fw.z = 0.0f;
	glm::vec3 v0 = E (p)->origin;
	glm::vec3 v1 = qbi::normalize (fw) * 128.0f;
	G->vr_rwg_spot = v0 + v1;
	// (vr_ragsmash_test 3: the dogs only, from trial 12)
	G->vr_rwg_trial = xFirst;
	qc::VR_RWG_Spawn (p);
}

// vr_ragsmash_test.qc:193
void VR_RWG_Finish ()
{
	QCPP_FN (VR_RWG_Finish);
	qc::VR_RWG_SetVariant (0.0f);
	bi::cvar_set (QS ("vr_knockdown_chance"), Str (QI (bi::ftos (G->vr_rwg_keep_chance).bits ())));
	float c = 0.0f;
	while (frame.turn () && (c < 8.0f))
	{
		int ternary = c >= 4.0f ? QS ("dog").id () : QS ("grunt").id ();
		int t90 = qc::VR_RWG_Variant (c - (4.0f * qbi::floor (c / 4.0f))).id ();
		int cell = bi::sprintf (QS ("%s, %s"), ternary, QF (t90)).id ();
		float t0 = game::at (G->vr_rwg_sum_h, c);
		float t91 = game::at (G->vr_rwg_sum_n, c);
		int height = bi::sprintf (QS ("its middle %.1f units up while a ragdoll"), t0 / qbi::max_ (1.0f, t91)).id ();
		t0 = game::at (G->vr_rwg_sum_rag, c) / 3.0f;
		float t1 = game::at (G->vr_rwg_sum_wall, c) / 3.0f;
		float t2 = game::at (G->vr_rwg_sum_prop, c) / 3.0f;
		float t3 = game::at (G->vr_rwg_sum_most, c) / 3.0f;
		float t92 = game::at (G->vr_rwg_sum_kd, c);
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (QS ("wallglue: mean %s: rag %.2f s, at the wall %.2f s, propped %.2f s (longest %.2f s), knocked down %g of 3, %s\n"),
		                 cell,
		                 t0,
		                 t1,
		                 t2,
		                 t3,
		                 t92,
		                 height)
		        .bits ())));
		c = c + 1.0f;
	}
	G->vr_rwg_state = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_ragsmash_test.qc:209
void VR_RWG_Frame (Ent p)
{
	QCPP_FN (VR_RWG_Frame);
	float t0;
	int g_ = G->vr_rwg_g.ofs ();
	G->vr_rwg_frames = G->vr_rwg_frames + 1.0f;
	if (QCPP_ENOT (g_) || (E (g_)->health <= 0.0f) || ((G->vr_rwg_state < 3.0f) && (G->vr_rwg_frames > 360.0f)))
	{
		bi::sprintf (QS ("trial %g: its monster spawned and lived (state %g)"), G->vr_rwg_trial, G->vr_rwg_state);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_RWG_Finish ();
		return;
	}
	if (G->vr_rwg_state == 1.0f)
	{
		if (G->vr_rwg_frames < 10.0f)
		{
			// (its spawn done: its health set as it starts)
			return;
		}
		G->vr_rst_g = Ent (g_);
		float w = qc::VR_RST_FindWall ();
		if (w >= 1000.0f)
		{
			bi::sprintf (QS ("trial %g: a wall within 256 units"), G->vr_rwg_trial);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			qc::VR_RWG_Finish ();
			return;
		}
		float open = qc::VR_RWG_Var () == 3.0f;
		bi::setorigin (Ent (g_),
		               E (g_)->origin + (G->vr_rst_way * ((w - E (g_)->maxs.x) - (open != 0.0f ? 120.0f : 8.0f))));
		bi::vectoyaw (G->vr_rst_wn * (open != 0.0f ? -1.0f : 1.0f));
		QSETF (g_, fld::angles_y, 706574, F (OFS_RETURN));
		Ent (g_).set (&qfields::ideal_yaw, E (g_)->angles.y);
		Ent (g_).set (&qfields::health, 1000.0f);
		G->vr_rwg_half = E (g_)->maxs.x;
		G->vr_rwg_h = E (g_)->maxs.z - E (g_)->mins.z;
		G->vr_rwg_floor = E (g_)->origin.z + E (g_)->mins.z;
		bi::setorigin (p,
		               E (g_)->origin +
		                   ((G->vr_rst_wn * ((E (g_)->maxs.x + 16.0f) + 40.0f)) * (open != 0.0f ? -1.0f : 1.0f)));
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (g_).set (&qfields::enemy, p);
		G->vr_rwg_state = 2.0f;
		G->vr_rwg_frames = 0.0f;
		return;
	}
	if (G->vr_rwg_state == 2.0f)
	{
		if (G->vr_rwg_frames < 18.0f)
		{
			return;
		}
		G->vr_rwg_up = 0.0f;
		G->vr_rwg_run = 0.0f;
		G->vr_rwg_wallmost = 0.0f;
		G->vr_rwg_stg = 0.0f;
		G->vr_rwg_kd = 0.0f;
		G->vr_rwg_prop = 0.0f;
		G->vr_rwg_wallf = 0.0f;
		G->vr_rwg_rag = 0.0f;
		Ent (g_).set (&qfields::enemy, p);
		{
			const SelfScope selfScope (p);
			G->vr_bash_exhaust_dmg = 0.0f;
			G->vr_bash_exhaust_push = 0.0f;
			// VR_Bash_Hit(g, g.origin + '0 0 16', vr_rst_way * (VR_RWG_Var() == 3 ? -1 : 1), QVR_HITKIND_SHOVE, -1, 0,
			glm::vec3 v0 = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
			float ternary_77507 = qc::VR_RWG_Var () == 3.0f ? -1.0f : 1.0f;
			glm::vec3 v1 = G->vr_rst_way * ternary_77507;
			qc::VR_Bash_Hit (Ent (g_), v0, v1, 4.0f, -1.0f, 0.0f, qc::VR_Shove_HandsPush (1.0f));
		}
		G->vr_rwg_hsum = 0.0f;
		G->vr_rwg_state = 3.0f;
		G->vr_rwg_frames = 0.0f;
		return;
	}
	float rag = bi::isragdoll (Ent (g_));
	G->vr_rwg_kd = G->vr_rwg_kd || float ((G->vr_rwg_kd != 0.0f) || (E (g_)->vr_knockdown == 1.0f)) ? 1.0f : 0.0f;
	G->vr_rwg_stg = G->vr_rwg_stg || E (g_)->vr_kd_stagger ? 1.0f : 0.0f;
	float near_ = 0.0f;
	float propped = 0.0f;
	if (rag != 0.0f)
	{
		glm::vec3 mid = bi::ragdollpoint (Ent (g_), 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
		near_ = qdot (mid - G->vr_rst_wall, G->vr_rst_wn) <= (G->vr_rwg_half + 12.0f);
		propped = near_ && ((mid.z - G->vr_rwg_floor) > (G->vr_rwg_h / 3.0f));
		G->vr_rwg_hsum = G->vr_rwg_hsum + (mid.z - G->vr_rwg_floor);
		G->vr_rwg_rag = G->vr_rwg_rag + 1.0f;
	}
	G->vr_rwg_wallf = G->vr_rwg_wallf + (near_ != 0.0f ? 1.0f : 0.0f);
	G->vr_rwg_prop = G->vr_rwg_prop + (propped != 0.0f ? 1.0f : 0.0f);
	G->vr_rwg_run = propped != 0.0f ? G->vr_rwg_run + 1.0f : 0.0f;
	G->vr_rwg_wallmost = qbi::max_ (G->vr_rwg_wallmost, G->vr_rwg_run);
	G->vr_rwg_up = rag || E (g_)->vr_knockdown ? 0.0f : G->vr_rwg_up + 1.0f;
	if ((G->vr_rwg_up < 72.0f) && (G->vr_rwg_frames < 720.0f))
	{
		return;
	}
	float c = qbi::floor (G->vr_rwg_trial / 3.0f);
	// (fast mode: a frame is 1/72 s of game time)
	float tick = 0.013888889f;
	F (OFS_RETURN) = game::at (G->vr_rwg_sum_rag, c);
	game::ref (G->vr_rwg_sum_rag, c) = F (OFS_RETURN) + (G->vr_rwg_rag * tick);
	F (OFS_RETURN) = game::at (G->vr_rwg_sum_wall, c);
	game::ref (G->vr_rwg_sum_wall, c) = F (OFS_RETURN) + (G->vr_rwg_wallf * tick);
	F (OFS_RETURN) = game::at (G->vr_rwg_sum_prop, c);
	game::ref (G->vr_rwg_sum_prop, c) = F (OFS_RETURN) + (G->vr_rwg_prop * tick);
	F (OFS_RETURN) = game::at (G->vr_rwg_sum_most, c);
	game::ref (G->vr_rwg_sum_most, c) = F (OFS_RETURN) + (G->vr_rwg_wallmost * tick);
	float t2 = game::at (G->vr_rwg_sum_kd, c);
	float ternary_77522 = G->vr_rwg_kd != 0.0f ? 1.0f : 0.0f;
	game::ref (G->vr_rwg_sum_kd, c) = t2 + ternary_77522;
	float hmean = G->vr_rwg_hsum / qbi::max_ (1.0f, G->vr_rwg_rag);
	if (G->vr_rwg_rag >= 36.0f)
	{
		t0 = game::at (G->vr_rwg_sum_h, c) + hmean;
		game::ref (G->vr_rwg_sum_h, c) = t0;
		t0 = game::at (G->vr_rwg_sum_n, c) + 1.0f;
		game::ref (G->vr_rwg_sum_n, c) = t0;
	}
	int ternary_77525 = G->vr_rwg_kd != 0.0f ? QS ("knocked down").id () : QS ("kept its feet").id ();
	int how = bi::sprintf (QS ("%s%s%s, its middle %.1f up"),
	                       ternary_77525,
	                       G->vr_rwg_stg != 0.0f ? QS (", staggered").id () : QS ("").id (),
	                       G->vr_rwg_up < 72.0f ? QS (", NOT UP after 10 s").id () : QS ("").id (),
	                       hmean)
	              .id ();
	int ternary_77529 = G->vr_rwg_trial >= 12.0f ? QS ("dog").id () : QS ("grunt").id ();
	I (OFS_RETURN) = qc::VR_RWG_Variant (qc::VR_RWG_Var ()).id ();
	int cell = bi::sprintf (QS ("%s, %s, %g"), ternary_77529, F (OFS_RETURN), G->vr_rwg_trial - (3.0f * c)).id ();
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (QS ("wallglue: %s: rag %.2f s, at the wall %.2f s, propped %.2f s (longest %.2f s), %s\n"),
	                 cell,
	                 G->vr_rwg_rag * tick,
	                 G->vr_rwg_wallf * tick,
	                 G->vr_rwg_prop * tick,
	                 G->vr_rwg_wallmost * tick,
	                 how)
	        .bits ())));
	t0 = G->vr_rwg_up >= 72.0f && (G->vr_rwg_wallmost * tick) <= qk::VR_RWG_MOST;
	bi::sprintf (QS ("trial %g: up again within 10 s, propped against the wall at most %g s in one run (%.2f s)"),
	             G->vr_rwg_trial,
	             qk::VR_RWG_MOST,
	             G->vr_rwg_wallmost * tick);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (g_));
	G->vr_rwg_g = G->world;
	G->vr_rwg_trial = G->vr_rwg_trial + 1.0f;
	if (G->vr_rwg_trial >= qk::VR_RWG_TRIALS)
	{
		qc::VR_RWG_Finish ();
		return;
	}
	qc::VR_RWG_Spawn (p);
}

// vr_ragsmash_test.qc:327
void VR_RagSmash_TestFrame ()
{
	QCPP_FN (VR_RagSmash_TestFrame);
	float t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (G->vr_rwg_state > 0.0f)
	{
		if (p)
		{
			qc::VR_RWG_Frame (Ent (p));
		}
		return;
	}
	if (G->vr_rst_state == 0.0f)
	{
		float request = qbi::cvar_hget (G->cvarh_vr_ragsmash_test);
		if ((!request) || QCPP_ENOT (p))
		{
			return;
		}
		bi::cvar_set (QS ("vr_ragsmash_test"), QS ("0"));
		if (request == 1.0f)
		{
			qc::VR_RST_Begin (Ent (p));
		}
		if (request == 2.0f)
		{
			qc::VR_RWG_Begin (Ent (p), 0.0f);
		}
		if (request == 3.0f)
		{
			qc::VR_RWG_Begin (Ent (p), 12.0f);
		}
		return;
	}
	G->vr_rst_frames = G->vr_rst_frames + 1.0f;
	if ((G->vr_rst_frames > qk::VR_RST_GIVEUP) || QCPP_ENOT (G->vr_rst_g) || E (G->vr_rst_g)->vr_gib)
	{
		bi::isragdoll (G->vr_rst_g);
		bi::sprintf (QS ("timed out (or the corpse gone) in state %g (%s ragdoll %g health %g, still %g frames)"),
		             G->vr_rst_state,
		             E (G->vr_rst_g)->classname.bits (),
		             F (OFS_RETURN),
		             E (G->vr_rst_g)->health,
		             G->vr_rst_still);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_RST_Finish ();
		return;
	}
	if (G->vr_rst_state == 1.0f)
	{
		if (G->vr_rst_frames < 10.0f)
		{
			return;
		}
		float w = qc::VR_RST_FindWall ();
		if (w < 1000.0f)
		{
			bi::setorigin (G->vr_rst_g,
			               E (G->vr_rst_g)->origin + (G->vr_rst_way * ((w - 48.0f) - E (G->vr_rst_g)->maxs.x)));
		}
		qc::T_Damage (G->vr_rst_g, G->world, Ent (p), E (G->vr_rst_g)->health + 1.0f);
		G->vr_rst_state = 2.0f;
		G->vr_rst_frames = 0.0f;
		G->vr_rst_still = 0.0f;
		return;
	}
	if ((G->vr_rst_state >= 3.0f) && (G->vr_rst_first < 0.0f) && (G->vr_rsmash_sounds > G->vr_rst_s0))
	{
		G->vr_rst_first = qbi::fabs (qdot (G->vr_rsmash_at - G->vr_rst_wall, G->vr_rst_wn));
	}
	if (!qc::VR_RST_Settled () || (G->vr_rst_frames < 36.0f))
	{
		return;
	}
	if (G->vr_rst_state == 2.0f)
	{
		qc::VR_Test_Check (float (bi::isragdoll (G->vr_rst_g) && (E (G->vr_rst_g)->health <= 0.0f)),
		                   QS ("the grunt is a corpse ragdoll"));
		float d = qc::VR_RST_FindWall ();
		t0 = d < 160.0f;
		bi::sprintf (QS ("a wall near it (%.0f units)"), d);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (d >= 160.0f)
		{
			qc::VR_RST_Finish ();
			return;
		}
		qc::VR_RST_Fling (9.0f, 0.5f);
		G->vr_rst_state = 3.0f;
		return;
	}
	if (G->vr_rst_state == 3.0f)
	{
		t0 = G->vr_rsmash_strikes > G->vr_rst_k0;
		bi::sprintf (QS ("the hard fling struck (%g strikes, fastest %.1f m/s)"),
		             G->vr_rsmash_strikes - G->vr_rst_k0,
		             G->vr_rsmash_fastest);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->vr_rsmash_sounds > G->vr_rst_s0;
		bi::sprintf (QS ("it sounded (%g)"), G->vr_rsmash_sounds - G->vr_rst_s0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->vr_rsmash_bloods > G->vr_rst_b0;
		bi::sprintf (QS ("it bled (%g)"), G->vr_rsmash_bloods - G->vr_rst_b0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->vr_rst_first >= 0.0f) && (G->vr_rst_first <= 24.0f);
		bi::sprintf (QS ("the first smash at the wall (%.1f units off its plane)"), G->vr_rst_first);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float t90 = qc::VR_RST_FindWall ();
		qc::VR_Test_Print (Str (QI (bi::sprintf (QS ("ragsmash: the wall %.0f units off its middle\n"), t90).bits ())));
		// (up off the floor, a new touch: it lands back on it as softly)
		qc::VR_RST_Fling (1.0f, 2.4000001f);
		G->vr_rst_state = 4.0f;
		return;
	}
	if (G->vr_rst_state == 4.0f)
	{
		qc::VR_Test_Print (Str (QI (bi::sprintf (QS ("ragsmash: settled at %v (%g strikes reported, fastest %.1f m/s)\n"),
		                                         (E (G->vr_rst_g)->absmin + E (G->vr_rst_g)->absmax) * 0.5f,
		                                         G->vr_rsmash_strikes - G->vr_rst_k0,
		                                         G->vr_rsmash_fastest)
		                                .bits ())));
		t0 = (G->vr_rsmash_sounds == G->vr_rst_s0) && (G->vr_rsmash_bloods == G->vr_rst_b0);
		bi::sprintf (QS ("the soft fling neither sounded nor bled (%g, %g)"),
		             G->vr_rsmash_sounds - G->vr_rst_s0,
		             G->vr_rsmash_bloods - G->vr_rst_b0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float s1 = G->vr_rsmash_sounds;
		float b1 = G->vr_rsmash_bloods;
		qc::VR_RagImpact_Hit (G->vr_rst_g, G->vr_rst_wall, 2.0f, 15.0f, 2.0f, 0.0f, G->vr_rst_wn);
		qc::VR_Test_Check (float ((G->vr_rsmash_sounds == s1) && (G->vr_rsmash_bloods == b1)),
		                   QS ("a slow touch (2 m/s): no sound, no blood"));
		qc::VR_RagImpact_Hit (G->vr_rst_g, G->vr_rst_wall, 5.0f, 30.0f, 5.0f, 1.0f, G->vr_rst_wn);
		qc::VR_Test_Check (float ((G->vr_rsmash_sounds == (s1 + 1.0f)) && (G->vr_rsmash_bloods == (b1 + 1.0f))),
		                   QS ("a held slam (5 m/s): a sound and blood"));
		qc::VR_RagImpact_Hit (G->vr_rst_g, G->vr_rst_wall, 5.0f, 30.0f, 5.0f, 1.0f, G->vr_rst_wn);
		qc::VR_Test_Check (float ((G->vr_rsmash_sounds == (s1 + 1.0f)) && (G->vr_rsmash_bloods == (b1 + 1.0f))),
		                   QS ("the same again at once: none (cooldown)"));
		float sv_ = qbi::cvar_hget (G->cvarh_vr_ragsmash_volume);
		t0 = qbi::fabs (sv_ - 1.35000002f) < 0.00100000005f &&
		     qbi::fabs (G->vr_rsmash_vol - qbi::min_ (4.0f, (0.25f + (0.75f * G->vr_rsmash_t)) * sv_)) < 0.00100000005f &&
		     (G->vr_rsmash_vol > 1.0f);
		bi::sprintf (QS ("the held slam's volume %.3f (strength %.2f, Smash Volume %.2f: louder than full)"),
		             G->vr_rsmash_vol,
		             G->vr_rsmash_t,
		             sv_);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float mult = qbi::cvar_hget (G->cvarh_vr_ragimpact_mult);
		t0 = 5.0f - qbi::max_ (0.25f, qbi::cvar_hget (G->cvarh_vr_ragimpact_held_speed));
		t0 = qc::VR_RagImpact_Amount (30.0f, t0);
		F (OFS_RETURN) = qc::VR_RagImpact_Piece (G->vr_rst_g, G->vr_rst_wall);
		float d1 = qc::VR_RagImpact_Scale (t0, F (OFS_RETURN));
		qc::VR_RagImpact_Hit (G->vr_rst_g, G->vr_rst_wall, 5.0f, 30.0f, 5.0f, 1.0f, G->vr_rst_wn);
		// (the shipped default: 1.25 since fc3f51a52)
		t0 = ((mult > 1.0f) && (d1 > 0.5f)) && qbi::fabs (G->vr_rimp_last - (d1 * mult)) < 0.00999999978f;
		bi::sprintf (QS ("Impact Multiplier %.2f: the strike %.2f -> %.2f damage"), mult, d1, G->vr_rimp_last);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_RST_Finish ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
