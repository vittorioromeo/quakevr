// vr_floataxe_test.cpp -- the game code of QuakeC's vr_floataxe_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_embed.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_floataxe_test.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int VR_FA_Kind = 4406;
constexpr int VR_FA_AtHead = 4407;
constexpr int VR_FA_Name = 4408;
constexpr int VR_FA_Begin = 4409;
constexpr int VR_FA_Floats = 4410;
constexpr int VR_FA_Head = 4411;
constexpr int VR_FA_Frame = 4412;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm an_axe_at_a_grunt_s {60396}; // "an axe at a grunt's head"
constexpr game::StrImm an_axe_at_a_zombie_s {60395}; // "an axe at a zombie's head"
constexpr game::StrImm an_axe_in_a_grunt_s {60397}; // "an axe in a grunt's chest, the grunt gibbed"
constexpr game::StrImm an_axe_in_a_grunt_s_2 {60398}; // "an axe in a grunt's chest, the grunt removed"
constexpr game::StrImm an_axe_in_a_zombie_s {60399}; // "an axe in a zombie's chest, the zombie gibbed"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm floataxe {60400}; // "floataxe"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_its_head_off_headless_g {60405}; // "%s: its head off (headless %g, health %g)"
constexpr game::StrImm s_never_floating_g_frames_held {60407}; // "%s: never floating (%g frames held still in nothing)"
constexpr game::StrImm s_no_monster_spawned {60401}; // "%s: no monster spawned"
constexpr game::StrImm s_s_after_g_s_the {60406}; // "%s: %s: after %g s the axe is %.1f units lower, kind %g, ..."
constexpr game::StrImm s_s_aimed_at_v_from {60402}; // "%s: %s: aimed at %v from its origin (box top %g)\n"
constexpr game::StrImm s_s_struck_at_2f_s {60403}; // "%s: %s: struck at %.2f s, kind %g, movetype %g, its host'..."
constexpr game::StrImm s_the_axe_falls_1f_units {60408}; // "%s: the axe falls (%.1f units in %g s, 8 at least; kind %..."
constexpr game::StrImm s_the_axe_stays_in_the {60404}; // "%s: the axe stays in the body (kind %g)"
constexpr game::StrImm vr_decap_thrown {51873}; // "vr_decap_thrown"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_floataxe_test.qc:24
float VR_FA_Kind (float c)
{
	const FnFrame frame (fnum::VR_FA_Kind);
	float ternary;
	// float(float c) VR_FA_Kind = { return (c == 0 || c == 4) ? 2 : 0; }; // zombie, grunt
	if ((c == 0.0f) || (c == 4.0f))
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_floataxe_test.qc:25
float VR_FA_AtHead (float c)
{
	const FnFrame frame (fnum::VR_FA_AtHead);
	// float(float c) VR_FA_AtHead = { return c <= 1; };
	return c <= 1.0f;
}

// vr_floataxe_test.qc:28
Str VR_FA_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FA_Name);
	if (c == 0.0f)
	{
		return qstr::an_axe_at_a_zombie_s;
	}
	if (c == 1.0f)
	{
		return qstr::an_axe_at_a_grunt_s;
	}
	if (c == 2.0f)
	{
		return qstr::an_axe_in_a_grunt_s;
	}
	if (c == 3.0f)
	{
		return qstr::an_axe_in_a_grunt_s_2;
	}
	return qstr::an_axe_in_a_zombie_s;
}

// vr_floataxe_test.qc:37
void VR_FA_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FA_Begin);
	qc::VR_Test_BeginFlags (qstr::floataxe, qk::VR_TEST_LOUD);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	G->vr_fa_case = 0.0f;
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	G->vr_et_on = 83.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_floataxe_test.qc:49
float VR_FA_Floats (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FA_Floats);
	if (E (w)->movetype != qk::MOVETYPE_NONE)
	{
		return 0.0f;
	}
	if (!QI (qc::VR_AxeStick_IsStuck (w)))
	{
		return 1.0f;
	}
	int h = E (w)->vr_stick_ent.ofs ();
	return qc::VR_AxeStick_InMonster (w) &&
	       ((h == G->world.ofs ()) || QCPP_SEQ (E (h)->model, qstr::empty) || (E (h)->modelindex != G->vr_fa_model));
}

// vr_floataxe_test.qc:64
glm::vec3 VR_FA_Head (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FA_Head);
	float hb = bi::ragdolllimbs (m, 3.0f);
	if (hb >= 0.0f)
	{
		// (its surface's point is its top: a zombie's blade would pass over, its handle striking)
		glm::vec3 v0 = bi::limbplace (m, hb, 3.0f) - glm::vec3 (0.0f, 0.0f, 3.0f);
		return v0;
	}
	return E (m)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->maxs.z - 8.0f));
}

// vr_floataxe_test.qc:74
void VR_FA_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FA_Frame);
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	int m = G->vr_et_m.ofs ();
	int w = G->vr_et_w.ofs ();
	if (G->vr_et_s == 0.0f)
	{
		if (G->vr_fa_case >= qk::VR_FA_CASES)
		{
			bi::cvar_set (qstr::vr_knockdown, qstr::n1);
			qc::VR_ET_Clean ();
			qc::VR_EH_ClearGibs ();
			qc::VR_Test_Verdict ();
			G->vr_et_on = 0.0f;
			return;
		}
		qc::VR_ET_Clean ();
		qc::VR_EH_ClearGibs ();
		bi::setorigin (Ent (p), G->vr_eh_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		float t90 = qc::VR_FA_Kind (G->vr_fa_case);
		G->vr_et_m = qc::VR_Test_Spawn (Ent (p), t90, E (p)->origin + (G->v_forward * 160.0f), E (p)->angles.y + 180.0f);
		qc::VR_ET_To (1.0f);
		return;
	}
	if (G->vr_et_s == 1.0f)
	{
		if (t < 0.300000012f)
		{
			// (on the floor, its pose taken)
			return;
		}
		if (m == G->world.ofs ())
		{
			I (OFS_RETURN) = qc::VR_FA_Name (G->vr_fa_case).id ();
			bi::sprintf (qstr::s_no_monster_spawned, F (OFS_RETURN));
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			G->vr_fa_case = G->vr_fa_case + 1.0f;
			qc::VR_ET_To (0.0f);
			return;
		}
		float head = qc::VR_FA_AtHead (G->vr_fa_case);
		glm::vec3 at = head != 0.0f ? qc::VR_FA_Head (Ent (m))
		                            : bi::limbplace (Ent (m), 0.0f, 3.0f) + glm::vec3 (0.0f, 0.0f, 6.0f);
		int t91 = qc::VR_FA_Name (G->vr_fa_case).id ();
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::s_s_aimed_at_v_from, G->vr_test_tag, QF (t91), at - E (m)->origin, E (m)->maxs.z).bits ())));
		glm::vec3 go = at - (E (p)->origin + glm::vec3 (0.0f, 0.0f, 22.0f));
		go.z = 0.0f;
		go = qbi::normalize (go);
		float fly = qk::VR_FA_FROM / (qk::VR_ET_SPEED * qc::VRMetersToUnits ());
		float drop = ((0.5f * qbi::cvar_hget (G->cvarh_sv_gravity)) * fly) * fly;
		// (the head: its blow kills, as decap_test.sh's `thrown`)
		Ent (m).set (&qfields::health, head != 0.0f ? 1.0f : qbi::max_ (E (m)->health, 500.0f));
		if (!QI (head))
		{
			G->vr_fa_keepcut = qbi::cvar_hget (G->cvarh_vr_decap_thrown);
			bi::cvar_set (qstr::vr_decap_thrown, qstr::n0);
		}
		G->vr_fa_model = E (m)->modelindex;
		G->vr_et_w = qc::VR_ET_ThrowAxe (game::self (),
		                                 (at - (go * qk::VR_FA_FROM)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * drop),
		                                 go,
		                                 head);
		qc::VR_ET_To (2.0f);
		return;
	}
	if (G->vr_et_s == 2.0f)
	{
		if ((E (w)->throwhit == qk::QVR_THROWHIT_HIT) || (E (w)->vr_stick_kind != 0.0f) || (t > qk::VR_FA_GIVEUP))
		{
			int t93 = qc::VR_FA_Name (G->vr_fa_case).id ();
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (qstr::s_s_struck_at_2f_s,
			                 G->vr_test_tag,
			                 QF (t93),
			                 t,
			                 E (w)->vr_stick_kind,
			                 E (w)->movetype,
			                 E (m)->health,
			                 E (m)->vr_headless)
			        .bits ())));
			if (!QI (qc::VR_FA_AtHead (G->vr_fa_case)))
			{
				bi::cvar_set (qstr::vr_decap_thrown, Str (QI (bi::ftos (G->vr_fa_keepcut).bits ())));
				float inIt = qc::VR_AxeStick_InMonster (Ent (w)) && (E (w)->vr_stick_ent.ofs () == m);
				I (OFS_RETURN) = qc::VR_FA_Name (G->vr_fa_case).id ();
				bi::sprintf (qstr::s_the_axe_stays_in_the, F (OFS_RETURN), E (w)->vr_stick_kind);
				qc::VR_Test_Check (inIt, Str (QI (F (OFS_RETURN))));
				if (!QI (inIt))
				{
					G->vr_fa_case = G->vr_fa_case + 1.0f;
					qc::VR_ET_To (0.0f);
					return;
				}
				qc::VR_ET_To (3.0f);
				return;
			}
			I (OFS_RETURN) = qc::VR_FA_Name (G->vr_fa_case).id ();
			bi::sprintf (qstr::s_its_head_off_headless_g, F (OFS_RETURN), E (m)->vr_headless, E (m)->health);
			qc::VR_Test_Check (E (m)->vr_headless, Str (QI (F (OFS_RETURN))));
			G->vr_fa_z0 = E (w)->origin.z;
			G->vr_fa_floatcount = 0.0f;
			qc::VR_ET_To (4.0f);
		}
		return;
	}
	if (G->vr_et_s == 3.0f)
	{
		if (t < 0.200000003f)
		{
			// (its stick settled)
			return;
		}
		G->vr_fa_z0 = E (w)->origin.z;
		G->vr_fa_floatcount = 0.0f;
		if (G->vr_fa_case == 3.0f)
		{
			bi::remove (Ent (m));
			G->vr_et_m = G->world;
			// (gibbed whole)
		}
		else
		{
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 2000.0f);
		}
		qc::VR_ET_To (4.0f);
		return;
	}
	if (G->vr_et_s == 4.0f)
	{
		F (OFS_RETURN) = qc::VR_FA_Floats (Ent (w));
		G->vr_fa_floatcount = G->vr_fa_floatcount + F (OFS_RETURN);
		if (t < qk::VR_FA_WATCH)
		{
			return;
		}
		float fell = G->vr_fa_z0 - E (w)->origin.z;
		int name = qc::VR_FA_Name (G->vr_fa_case).id ();
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::s_s_after_g_s_the,
		                 G->vr_test_tag,
		                 name,
		                 qk::VR_FA_WATCH,
		                 fell,
		                 E (w)->vr_stick_kind,
		                 E (w)->movetype,
		                 G->vr_fa_floatcount)
		        .bits ())));
		float t0 = G->vr_fa_floatcount <= 3.0f;
		bi::sprintf (qstr::s_never_floating_g_frames_held, name, G->vr_fa_floatcount);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = !qc::VR_AxeStick_IsStuck (Ent (w)) && E (w)->movetype != qk::MOVETYPE_NONE && (fell >= 8.0f);
		bi::sprintf (qstr::s_the_axe_falls_1f_units, name, fell, qk::VR_FA_WATCH, E (w)->vr_stick_kind, E (w)->movetype);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_fa_case = G->vr_fa_case + 1.0f;
		qc::VR_ET_To (0.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
