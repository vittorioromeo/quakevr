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
	// if(c == 0) { return "an axe at a zombie's head"; }
	if (c == 0.0f)
	{
		return qstr::an_axe_at_a_zombie_s;
	}
	// if(c == 1) { return "an axe at a grunt's head"; }
	if (c == 1.0f)
	{
		return qstr::an_axe_at_a_grunt_s;
	}
	// if(c == 2) { return "an axe in a grunt's chest, the grunt gibbed"; }
	if (c == 2.0f)
	{
		return qstr::an_axe_in_a_grunt_s;
	}
	// if(c == 3) { return "an axe in a grunt's chest, the grunt removed"; }
	if (c == 3.0f)
	{
		return qstr::an_axe_in_a_grunt_s_2;
	}
	// return "an axe in a zombie's chest, the zombie gibbed";
	return qstr::an_axe_in_a_zombie_s;
}

// vr_floataxe_test.qc:37
void VR_FA_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FA_Begin);
	// VR_Test_BeginFlags("floataxe", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::floataxe, qk::VR_TEST_LOUD);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// vr_fa_case = 0;
	G->vr_fa_case = 0.0f;
	// cvar_set("vr_knockdown", "0");
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// vr_et_on = 83;
	G->vr_et_on = 83.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_floataxe_test.qc:49
float VR_FA_Floats (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FA_Floats);
	float t0;
	int t2 = I (85778); // (read before written on a path: the VM's slot)
	int h;
	bool t1;
	// if(w.movetype != MOVETYPE_NONE)
	if (E (w)->movetype != qk::MOVETYPE_NONE)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_AxeStick_IsStuck(w))
	t0 = qc::VR_AxeStick_IsStuck (w);
	if (!QI (t0))
	{
		// return TRUE;
		return 1.0f;
	}
	// entity h = w.vr_stick_ent;
	h = E (w)->vr_stick_ent.ofs ();
	// return VR_AxeStick_InMonster(w) && (h == world || h.model == "" || h.modelindex != vr_fa_model);
	t0 = qc::VR_AxeStick_InMonster (w);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = h == G->world.ofs ();
		if (!t1)
		{
			t2 = QI (QCPP_SEQ (E (h)->model, qstr::empty));
		}
		t1 = t1 || QF (t2);
		if (!t1)
		{
			t2 = QI (E (h)->modelindex != G->vr_fa_model);
		}
		t1 = t1 || QF (t2);
	}
	return t0 && t1;
}

// vr_floataxe_test.qc:64
glm::vec3 VR_FA_Head (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FA_Head);
	float hb;
	glm::vec3 v0;
	// float hb = ragdolllimbs(m, 3);
	hb = bi::ragdolllimbs (m, 3.0f);
	// if(hb >= 0)
	if (hb >= 0.0f)
	{
		// return limbplace(m, hb, 3) - '0 0 3'; // (its surface's point is its top: a zombie's blade would pass over, its handle striking)
		v0 = bi::limbplace (m, hb, 3.0f) - glm::vec3 (0.0f, 0.0f, 3.0f);
		return v0;
	}
	// return m.origin + '0 0 1' * (m.maxs_z - 8);
	return E (m)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->maxs.z - 8.0f));
}

// vr_floataxe_test.qc:74
void VR_FA_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FA_Frame);
	float t2 = F (85777); // (read before written on a path: the VM's slot)
	float t, head, fly, drop, ternary_77515, inIt, fell, t0;
	int p, m, w, name;
	glm::vec3 at, ternary, go, v0;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// entity m = vr_et_m;
	m = G->vr_et_m.ofs ();
	// entity w = vr_et_w;
	w = G->vr_et_w.ofs ();
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// if(vr_fa_case >= VR_FA_CASES)
		if (G->vr_fa_case >= qk::VR_FA_CASES)
		{
			// cvar_set("vr_knockdown", "1");
			bi::cvar_set (qstr::vr_knockdown, qstr::n1);
			// VR_ET_Clean();
			qc::VR_ET_Clean ();
			// VR_EH_ClearGibs();
			qc::VR_EH_ClearGibs ();
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// return;
			return;
		}
		// VR_ET_Clean();
		qc::VR_ET_Clean ();
		// VR_EH_ClearGibs();
		qc::VR_EH_ClearGibs ();
		// setorigin(p, vr_eh_home);
		bi::setorigin (Ent (p), G->vr_eh_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// makevectors([0, p.angles_y, 0]);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		// vr_et_m = VR_Test_Spawn(p, VR_FA_Kind(vr_fa_case), p.origin + v_forward * 160, p.angles_y + 180);
		F (OFS_RETURN) = qc::VR_FA_Kind (G->vr_fa_case);
		G->vr_et_m = qc::VR_Test_Spawn (Ent (p), F (OFS_RETURN), E (p)->origin + (G->v_forward * 160.0f), E (p)->angles.y + 180.0f);
		// VR_ET_To(1);
		qc::VR_ET_To (1.0f);
		// return;
		return;
	}
	// if(vr_et_s == 1)
	if (G->vr_et_s == 1.0f)
	{
		// if(t < 0.3)
		if (t < 0.300000012f)
		{
			// return; // (on the floor, its pose taken)
			return;
		}
		// if(m == world)
		if (m == G->world.ofs ())
		{
			// VR_Test_Check(FALSE, sprintf("%s: no monster spawned", VR_FA_Name(vr_fa_case)));
			I (OFS_RETURN) = qc::VR_FA_Name (G->vr_fa_case).id ();
			bi::sprintf (qstr::s_no_monster_spawned, F (OFS_RETURN));
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			// vr_fa_case = vr_fa_case + 1;
			G->vr_fa_case = G->vr_fa_case + 1.0f;
			// VR_ET_To(0);
			qc::VR_ET_To (0.0f);
			// return;
			return;
		}
		// float head = VR_FA_AtHead(vr_fa_case);
		head = qc::VR_FA_AtHead (G->vr_fa_case);
		// vector at = head ? VR_FA_Head(m) : (limbplace(m, 0, 3) + '0 0 6');
		if (head != 0.0f)
		{
			v0 = qc::VR_FA_Head (Ent (m));
			ternary = v0;
		}
		else
		{
			ternary = bi::limbplace (Ent (m), 0.0f, 3.0f) + glm::vec3 (0.0f, 0.0f, 6.0f);
		}
		at = ternary;
		// VR_Test_Print(sprintf("%s: %s: aimed at %v from its origin (box top %g)\n", vr_test_tag, VR_FA_Name(vr_fa_case), at - m.origin, m.maxs_z));
		I (OFS_RETURN) = qc::VR_FA_Name (G->vr_fa_case).id ();
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::s_s_aimed_at_v_from, G->vr_test_tag, F (OFS_RETURN), at - E (m)->origin, E (m)->maxs.z).bits ())));
		// vector go = at - (p.origin + '0 0 22');
		go = at - (E (p)->origin + glm::vec3 (0.0f, 0.0f, 22.0f));
		// go_z = 0;
		go.z = 0.0f;
		// go = normalize(go);
		go = qbi::normalize (go);
		// float fly = VR_FA_FROM / (VR_ET_SPEED * VRMetersToUnits());
		F (OFS_RETURN) = qc::VRMetersToUnits ();
		fly = qk::VR_FA_FROM / (qk::VR_ET_SPEED * F (OFS_RETURN));
		// float drop = 0.5 * cvar_hget(cvarh_sv_gravity) * fly * fly;
		t0 = 0.5f * qbi::cvar_hget (G->cvarh_sv_gravity);
		drop = (t0 * fly) * fly;
		// m.health = head ? 1 : max(m.health, 500); // (the head: its blow kills, as decap_test.sh's `thrown`)
		if (head != 0.0f)
		{
			ternary_77515 = 1.0f;
		}
		else
		{
			ternary_77515 = qbi::max_ (E (m)->health, 500.0f);
		}
		Ent (m).set (&qfields::health, ternary_77515);
		// if(!head)
		if (!QI (head))
		{
			// vr_fa_keepcut = cvar_hget(cvarh_vr_decap_thrown);
			G->vr_fa_keepcut = qbi::cvar_hget (G->cvarh_vr_decap_thrown);
			// cvar_set("vr_decap_thrown", "0");
			bi::cvar_set (qstr::vr_decap_thrown, qstr::n0);
		}
		// vr_fa_model = m.modelindex;
		G->vr_fa_model = E (m)->modelindex;
		// vr_et_w = VR_ET_ThrowAxe(at - go * VR_FA_FROM + '0 0 1' * drop, go, head);
		G->vr_et_w = qc::VR_ET_ThrowAxe (game::self (),
		                                 (at - (go * qk::VR_FA_FROM)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * drop),
		                                 go,
		                                 head);
		// VR_ET_To(2);
		qc::VR_ET_To (2.0f);
		// return;
		return;
	}
	// if(vr_et_s == 2)
	if (G->vr_et_s == 2.0f)
	{
		// if(w.throwhit == QVR_THROWHIT_HIT || w.vr_stick_kind != 0 || t > VR_FA_GIVEUP)
		t0 = E (w)->throwhit == qk::QVR_THROWHIT_HIT;
		if (!QI (t0))
		{
			t2 = E (w)->vr_stick_kind != 0.0f;
		}
		t0 = t0 || t2;
		if (t0 || (t > G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
		{
			// VR_FA_Name(vr_fa_case), t, w.vr_stick_kind, w.movetype, m.health, m.vr_headless));
			I (OFS_RETURN) = qc::VR_FA_Name (G->vr_fa_case).id ();
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (qstr::s_s_struck_at_2f_s,
			                 G->vr_test_tag,
			                 F (OFS_RETURN),
			                 t,
			                 E (w)->vr_stick_kind,
			                 E (w)->movetype,
			                 E (m)->health,
			                 E (m)->vr_headless)
			        .bits ())));
			// if(!VR_FA_AtHead(vr_fa_case))
			t0 = qc::VR_FA_AtHead (G->vr_fa_case);
			if (!QI (t0))
			{
				// cvar_set("vr_decap_thrown", ftos(vr_fa_keepcut));
				bi::cvar_set (qstr::vr_decap_thrown, Str (QI (bi::ftos (G->vr_fa_keepcut).bits ())));
				// float inIt = VR_AxeStick_InMonster(w) && w.vr_stick_ent == m;
				t0 = qc::VR_AxeStick_InMonster (Ent (w));
				t2 = t0 != 0.0f;
				if (QI (t2))
				{
					t2 = E (w)->vr_stick_ent.ofs () == m;
				}
				inIt = t0 && t2;
				// VR_Test_Check(inIt, sprintf("%s: the axe stays in the body (kind %g)", VR_FA_Name(vr_fa_case), w.vr_stick_kind));
				I (OFS_RETURN) = qc::VR_FA_Name (G->vr_fa_case).id ();
				bi::sprintf (qstr::s_the_axe_stays_in_the, F (OFS_RETURN), E (w)->vr_stick_kind);
				qc::VR_Test_Check (inIt, Str (QI (F (OFS_RETURN))));
				// if(!inIt)
				if (!QI (inIt))
				{
					// vr_fa_case = vr_fa_case + 1;
					G->vr_fa_case = G->vr_fa_case + 1.0f;
					// VR_ET_To(0);
					qc::VR_ET_To (0.0f);
					// return;
					return;
				}
				// VR_ET_To(3);
				qc::VR_ET_To (3.0f);
				// return;
				return;
			}
			// VR_Test_Check(m.vr_headless, sprintf("%s: its head off (headless %g, health %g)", VR_FA_Name(vr_fa_case), m.vr_headless, m.health));
			I (OFS_RETURN) = qc::VR_FA_Name (G->vr_fa_case).id ();
			bi::sprintf (qstr::s_its_head_off_headless_g, F (OFS_RETURN), E (m)->vr_headless, E (m)->health);
			qc::VR_Test_Check (E (m)->vr_headless, Str (QI (F (OFS_RETURN))));
			// vr_fa_z0 = w.origin_z;
			G->vr_fa_z0 = E (w)->origin.z;
			// vr_fa_floatcount = 0;
			G->vr_fa_floatcount = 0.0f;
			// VR_ET_To(4);
			qc::VR_ET_To (4.0f);
		}
		// return;
		return;
	}
	// if(vr_et_s == 3)
	if (G->vr_et_s == 3.0f)
	{
		// if(t < 0.2)
		if (t < 0.200000003f)
		{
			// return; // (its stick settled)
			return;
		}
		// vr_fa_z0 = w.origin_z;
		G->vr_fa_z0 = E (w)->origin.z;
		// vr_fa_floatcount = 0;
		G->vr_fa_floatcount = 0.0f;
		// if(vr_fa_case == 3)
		if (G->vr_fa_case == 3.0f)
		{
			// remove(m);
			bi::remove (Ent (m));
			// vr_et_m = world;
			G->vr_et_m = G->world;
			// else
			// T_Damage(m, p, p, 2000); // (gibbed whole)
		}
		else
		{
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 2000.0f);
			// VR_ET_To(4);
		}
		qc::VR_ET_To (4.0f);
		// return;
		return;
	}
	// if(vr_et_s == 4)
	if (G->vr_et_s == 4.0f)
	{
		// vr_fa_floatcount = vr_fa_floatcount + VR_FA_Floats(w);
		F (OFS_RETURN) = qc::VR_FA_Floats (Ent (w));
		G->vr_fa_floatcount = G->vr_fa_floatcount + F (OFS_RETURN);
		// if(t < VR_FA_WATCH)
		if (t < qk::VR_FA_WATCH)
		{
			// return;
			return;
		}
		// float fell = vr_fa_z0 - w.origin_z;
		fell = G->vr_fa_z0 - E (w)->origin.z;
		// string name = VR_FA_Name(vr_fa_case);
		name = qc::VR_FA_Name (G->vr_fa_case).id ();
		// VR_FA_WATCH, fell, w.vr_stick_kind, w.movetype, vr_fa_floatcount));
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
		// VR_Test_Check(vr_fa_floatcount <= 3, sprintf("%s: never floating (%g frames held still in nothing)", name, vr_fa_floatcount));
		t0 = G->vr_fa_floatcount <= 3.0f;
		bi::sprintf (qstr::s_never_floating_g_frames_held, name, G->vr_fa_floatcount);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(!VR_AxeStick_IsStuck(w) && w.movetype != MOVETYPE_NONE && fell >= 8,
		t0 = !qc::VR_AxeStick_IsStuck (Ent (w)) && E (w)->movetype != qk::MOVETYPE_NONE;
		t0 = t0 && (fell >= 8.0f);
		// sprintf("%s: the axe falls (%.1f units in %g s, 8 at least; kind %g, movetype %g)", name, fell, VR_FA_WATCH, w.vr_stick_kind, w.movetype));
		bi::sprintf (qstr::s_the_axe_falls_1f_units, name, fell, qk::VR_FA_WATCH, E (w)->vr_stick_kind, E (w)->movetype);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_fa_case = vr_fa_case + 1;
		G->vr_fa_case = G->vr_fa_case + 1.0f;
		// VR_ET_To(0);
		qc::VR_ET_To (0.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FA_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FA_Kind (F (OFS_PARM0));
}
void VR_FA_AtHead ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FA_AtHead (F (OFS_PARM0));
}
void VR_FA_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FA_Name (F (OFS_PARM0)).id ();
}
void VR_FA_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_FA_Begin ();
	QCPP_DONEG ();
}
void VR_FA_Floats ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FA_Floats (Ent (I (OFS_PARM0)));
}
void VR_FA_Head ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FA_Head (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_FA_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FA_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
