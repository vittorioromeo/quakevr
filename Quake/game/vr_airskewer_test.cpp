// vr_airskewer_test.cpp -- the game code of QuakeC's vr_airskewer_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_airskewer_test.h"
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
constexpr int VR_AS_Begin = 4413;
constexpr int VR_AS_Gib = 4414;
constexpr int VR_AS_Frame = 4415;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm airskewer {60409}; // "airskewer"
constexpr game::StrImm case_g_s_2f_s_his {60416}; // "case %g, %s (%.2f s; his throw %g): %s"
constexpr game::StrImm hanging_a_fast_thrust {60415}; // "hanging, a fast thrust"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm not_on_it {60418}; // "not on it"
constexpr game::StrImm on_the_blade {60417}; // "on the blade"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm thrown_a_fast_swing_across {60414}; // "thrown, a fast swing across"
constexpr game::StrImm thrown_a_fast_thrust {60412}; // "thrown, a fast thrust"
constexpr game::StrImm thrown_a_slow_push {60413}; // "thrown, a slow push"
constexpr game::StrImm tune_vr_embed_skewer_most_3 {60410}; // "tune vr_embed_skewer_most 3\n"
constexpr game::StrImm vr_embed {51991}; // "vr_embed"
constexpr game::StrImm vr_mock_hand_glide_0_nl {60411}; // "vr_mock_hand_glide 0\n+grabmain\n"
constexpr game::StrImm vr_mock_hand_glide_0_nl_2 {59421}; // "vr_mock_hand_glide 0\nvr_mock_hand_to main %v\n"
constexpr game::StrImm vr_mock_hand_glide_0_nl_3 {59417}; // "vr_mock_hand_glide 0\n"
constexpr game::StrImm vr_mock_hand_glide_g_nl {59144}; // "vr_mock_hand_glide %g\nvr_mock_hand_to main %v\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_airskewer_test.qc:26
void VR_AS_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AS_Begin);
	// VR_Test_BeginFlags("airskewer", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::airskewer, qk::VR_TEST_LOUD);
	// cvar_set("vr_embed", "1");
	bi::cvar_set (qstr::vr_embed, qstr::n1);
	// localcmd("tune vr_embed_skewer_most 3\n");
	bi::localcmd (qstr::tune_vr_embed_skewer_most_3);
	// localcmd("vr_mock_hand_glide 0\n+grabmain\n");
	bi::localcmd (qstr::vr_mock_hand_glide_0_nl);
	// vr_as_case = 0;
	G->vr_as_case = 0.0f;
	// vr_as_g = world;
	G->vr_as_g = G->world;
	// vr_et_on = 48;
	G->vr_et_on = 48.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_airskewer_test.qc:40
Ent VR_AS_Gib (Ent self, Ent p, glm::vec3 xAt, float xThrown)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AS_Gib);
	float gs, ternary;
	int g_, t0;
	glm::vec3 v0;
	// entity g = spawn();
	g_ = bi::spawn ().ofs ();
	// setmodel(g, "progs/gib1.mdl");
	bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
	// setsize(g, '0 0 0', '0 0 0');
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.think = SUB_Remove;
	Ent (g_).set (&qfields::think, G->SUB_Remove);
	// g.nextthink = time + 10;
	Ent (g_).set (&qfields::nextthink, G->time + 10.0f);
	// VR_MakeGibGrabbable(g);
	qc::VR_MakeGibGrabbable (Ent (g_));
	// VR_Gib_MakeDestroyable(g, 1);
	qc::VR_Gib_MakeDestroyable (Ent (g_), 1.0f);
	// setorigin(g, xAt - (g.mins + g.maxs) * 0.5);
	bi::setorigin (Ent (g_), xAt - ((E (g_)->mins + E (g_)->maxs) * 0.5f));
	// g.movetype = MOVETYPE_NONE;
	Ent (g_).set (&qfields::movetype, 0.0f);
	// if(xThrown)
	if (xThrown != 0.0f)
	{
		// g.carry_player = p;
		Ent (g_).set (&qfields::carry_player, p);
		// VR_Carry_Loose(g);
		qc::VR_Carry_Loose (Ent (g_));
		// VR_Carry_Throw(g, '0 0 1' * (VR_AS_THROW * VRMetersToUnits()));
		F (OFS_RETURN) = qc::VRMetersToUnits ();
		qc::VR_Carry_Throw (self, Ent (g_), glm::vec3 (0.0f, 0.0f, 1.0f) * (qk::VR_AS_THROW * F (OFS_RETURN)));
		// VR_Gib_Released(g, vlen(g.velocity), cVR_OffHand);
		qc::VR_Gib_Released (Ent (g_), qbi::vlen (E (g_)->velocity), qk::cVR_OffHand);
		// float gs = (g.gravity > 0) ? g.gravity : 1;
		if (E (g_)->gravity > 0.0f)
		{
			ternary = E (g_)->gravity;
		}
		else
		{
			ternary = 1.0f;
		}
		gs = ternary;
		// setorigin(g, g.origin - '0 0 1' * VR_AS_RISE);
		bi::setorigin (Ent (g_), E (g_)->origin - glm::vec3 (0.0f, 0.0f, 20.0f));
		// g.velocity = '0 0 1' * sqrt(2 * cvar_hget(cvarh_sv_gravity) * gs * VR_AS_RISE);
		t0 = QI (2.0f * qbi::cvar_hget (G->cvarh_sv_gravity));
		v0 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::sqrt ((QF (t0) * gs) * qk::VR_AS_RISE);
		Ent (g_).set (&qfields::velocity, v0);
		// vr_as_owned = (g.owner == p);
		G->vr_as_owned = E (g_)->owner == p;
	}
	// return g;
	return Ent (g_);
}

// vr_airskewer_test.qc:68
void VR_AS_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AS_Frame);
	float t2 = F (85778); // (read before written on a path: the VM's slot)
	float t3 = F (85779); // (read before written on a path: the VM's slot)
	float t10 = F (85795); // (read before written on a path: the VM's slot)
	float t, cm, speed, ternary_77516, on, want, ternary_77525, t0, t1, t4;
	int p, b, g_, what, ternary_77521, ternary_77522, ternary_77523, ternary_77524;
	glm::vec3 at, ternary, mid, move, v3;
	// entity p = self;
	p = self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
	// float cm = VRMetersToUnits();
	cm = qc::VRMetersToUnits ();
	// if(vr_et_s == 0 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_MainHand))
	t0 = G->vr_et_s == 0.0f;
	if (QI (t0))
	{
		t2 = (float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING);
		t3 = !t2;
		t4 = !t3;
		t10 = t4 + ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
	}
	if (t0 && t10)
	{
		// VR_EH_Give(WID_SWORD, 0);
		qc::VR_EH_Give (self, 13.0f, 0.0f);
		// vr_as_rest = VRGetHandPos(cVR_MainHand);
		G->vr_as_rest = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
		// VR_ET_To(1);
		qc::VR_ET_To (1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1)
	if (G->vr_et_s == 1.0f)
	{
		// localcmd(sprintf("vr_mock_hand_glide 0\nvr_mock_hand_to main %v\n", vr_as_rest));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_0_nl_2, G->vr_as_rest));
		// b.mh_far = '0 0 0';
		Ent (b).set (&qfields::mh_far, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_ET_To(2);
		qc::VR_ET_To (2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && t > 0.3 && b.mh_far != '0 0 0') // (settled: its line from this frame's melee)
	t1 = t > 0.300000012f;
	t0 = (G->vr_et_s == 2.0f) && t1;
	if (QI (t0))
	{
		t1 = qvne (E (b)->mh_far, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (t0 && t1)
	{
		// vr_as_way = normalize(b.mh_far - b.mh_grip);
		G->vr_as_way = qbi::normalize (E (b)->mh_far - E (b)->mh_grip);
		// vr_as_side = normalize([vr_as_way_y, -vr_as_way_x, 0]);
		v3.x = G->vr_as_way.y;
		v3.y = 0.0f - G->vr_as_way.x;
		v3.z = 0.0f;
		G->vr_as_side = qbi::normalize (v3);
		// vr_as_tip = b.mh_far;
		G->vr_as_tip = E (b)->mh_far;
		// vector at = vr_as_tip + vr_as_way * 14 + ((vr_as_case == 2) ? vr_as_side * 18 : '0 0 0');
		v3 = G->vr_as_tip + (G->vr_as_way * 14.0f);
		if (G->vr_as_case == 2.0f)
		{
			ternary = G->vr_as_side * 18.0f;
		}
		else
		{
			ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		at = v3 + ternary;
		// vr_as_g = VR_AS_Gib(p, at, vr_as_case != 3);
		G->vr_as_g = qc::VR_AS_Gib (self, Ent (p), at, float (G->vr_as_case != 3.0f));
		// VR_ET_To(3);
		qc::VR_ET_To (3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && ((vr_as_g.takedamage && (vr_as_case == 3 || vr_as_g.velocity_z <= 0)) || t > 1))
	t0 = G->vr_et_s == 3.0f;
	if (QI (t0))
	{
		t1 = E (G->vr_as_g)->takedamage;
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = G->vr_as_case == 3.0f || E (G->vr_as_g)->velocity.z <= 0.0f;
		}
		t1 = t1 && t2;
		t2 = t > 1.0f;
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// vector mid = vr_as_g.origin + (vr_as_g.mins + vr_as_g.maxs) * 0.5;
		mid = E (G->vr_as_g)->origin + ((E (G->vr_as_g)->mins + E (G->vr_as_g)->maxs) * 0.5f);
		// float speed = 5;
		speed = 5.0f;
		// if(vr_as_case == 2)
		if (G->vr_as_case == 2.0f)
		{
			// move = vr_as_side * -36;
			move = G->vr_as_side * -36.0f;
			// else
			// move = (mid - vr_as_tip) + vr_as_way * 16;
		}
		else
		{
			move = (mid - G->vr_as_tip) + (G->vr_as_way * 16.0f);
			// speed = (vr_as_case == 1) ? 0.6 : 5;
			if (G->vr_as_case == 1.0f)
			{
				ternary_77516 = 0.600000024f;
			}
			else
			{
				ternary_77516 = 5.0f;
			}
			speed = ternary_77516;
			// vr_as_glide = vlen(move) / (speed * cm);
		}
		G->vr_as_glide = qbi::vlen (move) / (speed * cm);
		// localcmd(sprintf("vr_mock_hand_glide %g\nvr_mock_hand_to main %v\n", vr_as_glide, VRGetHandPos(cVR_MainHand) + move));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_g_nl,
		                           G->vr_as_glide,
		                           ((self->handpos * 1.0f) + (self->offhandpos * 0.0f)) + move));
		// VR_ET_To(4);
		qc::VR_ET_To (4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 4 && (vr_as_g.vr_skewer_p == p || t > vr_as_glide + 0.3))
	t0 = G->vr_et_s == 4.0f;
	if (QI (t0))
	{
		t1 = E (G->vr_as_g)->vr_skewer_p.ofs () == p || t > (G->vr_as_glide + 0.300000012f);
	}
	if (t0 && t1)
	{
		// entity g = vr_as_g;
		g_ = G->vr_as_g.ofs ();
		// float on = (g.vr_skewer_p == p) && g.vr_gib && g.model != string_null;
		t1 = E (g_)->vr_gib;
		on = ((E (g_)->vr_skewer_p.ofs () == p) && t1) && QCPP_SNE (E (g_)->model, G->string_null);
		// float want = (vr_as_case == 0) || (vr_as_case == 3);
		t1 = G->vr_as_case == 3.0f;
		want = (G->vr_as_case == 0.0f) || t1;
		// string what = (vr_as_case == 0) ? "thrown, a fast thrust" : ((vr_as_case == 1) ? "thrown, a slow push" :
		if (G->vr_as_case == 0.0f)
		{
			ternary_77521 = qstr::thrown_a_fast_thrust.id ();
		}
		else
		{
			if (G->vr_as_case == 1.0f)
			{
				ternary_77522 = qstr::thrown_a_slow_push.id ();
				// ((vr_as_case == 2) ? "thrown, a fast swing across" : "hanging, a fast thrust"));
			}
			else
			{
				if (G->vr_as_case == 2.0f)
				{
					ternary_77523 = qstr::thrown_a_fast_swing_across.id ();
				}
				else
				{
					ternary_77523 = qstr::hanging_a_fast_thrust.id ();
				}
				ternary_77522 = ternary_77523;
			}
			ternary_77521 = ternary_77522;
		}
		what = ternary_77521;
		// VR_Test_Check(on == want && (vr_as_case == 3 || vr_as_owned), sprintf("case %g, %s (%.2f s; his throw %g): %s", vr_as_case, what,
		t0 = on == want && ((G->vr_as_case == 3.0f) || G->vr_as_owned);
		// vr_as_glide, vr_as_owned, on ? "on the blade" : "not on it"));
		if (on != 0.0f)
		{
			ternary_77524 = qstr::on_the_blade.id ();
		}
		else
		{
			ternary_77524 = qstr::not_on_it.id ();
		}
		bi::sprintf (qstr::case_g_s_2f_s_his, G->vr_as_case, what, G->vr_as_glide, G->vr_as_owned, ternary_77524);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// vr_as_owned = 0;
		G->vr_as_owned = 0.0f;
		// if(g.vr_skewer_p != world)
		if (E (g_)->vr_skewer_p != G->world)
		{
			// VR_Skewer_Off(g);
			qc::VR_Skewer_Off (Ent (g_));
		}
		// if(g.model != string_null || g.vr_gib)
		if (QCPP_SNE (E (g_)->model, G->string_null) || E (g_)->vr_gib)
		{
			// remove(g);
			bi::remove (Ent (g_));
		}
		// vr_as_g = world;
		G->vr_as_g = G->world;
		// vr_as_case = vr_as_case + 1;
		G->vr_as_case = G->vr_as_case + 1.0f;
		// VR_ET_To((vr_as_case >= VR_AS_CASES) ? 5 : 1);
		if (G->vr_as_case >= qk::VR_AS_CASES)
		{
			ternary_77525 = 5.0f;
		}
		else
		{
			ternary_77525 = 1.0f;
		}
		qc::VR_ET_To (ternary_77525);
		// };
		return;
	}
	// else if(vr_et_s == 5)
	if (G->vr_et_s == 5.0f)
	{
		// localcmd("vr_mock_hand_glide 0\n");
		bi::localcmd (qstr::vr_mock_hand_glide_0_nl_3);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AS_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AS_Begin ();
	QCPP_DONEG ();
}
void VR_AS_Gib ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AS_Gib (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_AS_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AS_Frame (game::self ());
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
