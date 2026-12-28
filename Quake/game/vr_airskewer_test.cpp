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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AS_Begin = 4413;
constexpr int VR_AS_Gib = 4414;
constexpr int VR_AS_Frame = 4415;
constexpr int SUB_Remove = 881;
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
	qc::VR_Test_BeginFlags (qstr::airskewer, qk::VR_TEST_LOUD);
	bi::cvar_set (qstr::vr_embed, qstr::n1);
	bi::localcmd (qstr::tune_vr_embed_skewer_most_3);
	bi::localcmd (qstr::vr_mock_hand_glide_0_nl);
	G->vr_as_case = 0.0f;
	G->vr_as_g = G->world;
	G->vr_et_on = 48.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_airskewer_test.qc:40
Ent VR_AS_Gib (Ent self, Ent p, glm::vec3 xAt, float xThrown)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AS_Gib);
	int g_ = bi::spawn ().ofs ();
	bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (g_).set (&qfields::nextthink, G->time + 10.0f);
	qc::VR_MakeGibGrabbable (Ent (g_));
	qc::VR_Gib_MakeDestroyable (Ent (g_), 1.0f);
	bi::setorigin (Ent (g_), xAt - ((E (g_)->mins + E (g_)->maxs) * 0.5f));
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (xThrown != 0.0f)
	{
		Ent (g_).set (&qfields::carry_player, p);
		qc::VR_Carry_Loose (Ent (g_));
		qc::VR_Carry_Throw (self, Ent (g_), glm::vec3 (0.0f, 0.0f, 1.0f) * (qk::VR_AS_THROW * qc::VRMetersToUnits ()));
		qc::VR_Gib_Released (Ent (g_), qbi::vlen (E (g_)->velocity), qk::cVR_OffHand);
		float gs = E (g_)->gravity > 0.0f ? E (g_)->gravity : 1.0f;
		// setorigin(g, g.origin - '0 0 1' * VR_AS_RISE);
		bi::setorigin (Ent (g_), E (g_)->origin - glm::vec3 (0.0f, 0.0f, 20.0f));
		Ent (g_).set (&qfields::velocity,
		              glm::vec3 (0.0f, 0.0f, 1.0f) *
		                  qbi::sqrt (((2.0f * qbi::cvar_hget (G->cvarh_sv_gravity)) * gs) * qk::VR_AS_RISE));
		G->vr_as_owned = E (g_)->owner == p;
	}
	return Ent (g_);
}

// vr_airskewer_test.qc:68
void VR_AS_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AS_Frame);
	float t10 = F (85795); // (read before written on a path: the VM's slot)
	int ternary_77521;
	glm::vec3 move, v3;
	int p = self.ofs ();
	float t = G->time - G->vr_et_t0;
	int b = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
	float cm = qc::VRMetersToUnits ();
	// if(vr_et_s == 0 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_MainHand))
	float t0 = G->vr_et_s == 0.0f;
	if (QI (t0))
	{
		float t4 = !(!((float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING)));
		t10 = t4 + ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
	}
	if (t0 && t10)
	{
		qc::VR_EH_Give (self, WID_SWORD, 0.0f);
		// vr_as_rest = VRGetHandPos(cVR_MainHand);
		G->vr_as_rest = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
		qc::VR_ET_To (1.0f);
		return;
	}
	if (G->vr_et_s == 1.0f)
	{
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_0_nl_2, G->vr_as_rest));
		Ent (b).set (&qfields::mh_far, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VR_ET_To (2.0f);
		return;
	}
	// (settled: its line from this frame's melee)
	if ((G->vr_et_s == 2.0f) && (t > 0.300000012f) && qvne (E (b)->mh_far, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		G->vr_as_way = qbi::normalize (E (b)->mh_far - E (b)->mh_grip);
		v3.x = G->vr_as_way.y;
		v3.y = 0.0f - G->vr_as_way.x;
		v3.z = 0.0f;
		G->vr_as_side = qbi::normalize (v3);
		G->vr_as_tip = E (b)->mh_far;
		glm::vec3 at = (G->vr_as_tip + (G->vr_as_way * 14.0f)) +
		               (G->vr_as_case == 2.0f ? G->vr_as_side * 18.0f : glm::vec3 (0.0f, 0.0f, 0.0f));
		G->vr_as_g = qc::VR_AS_Gib (self, Ent (p), at, float (G->vr_as_case != 3.0f));
		qc::VR_ET_To (3.0f);
		return;
	}
	if ((G->vr_et_s == 3.0f) &&
	    ((E (G->vr_as_g)->takedamage && (G->vr_as_case == 3.0f || E (G->vr_as_g)->velocity.z <= 0.0f)) || (t > 1.0f)))
	{
		glm::vec3 mid = E (G->vr_as_g)->origin + ((E (G->vr_as_g)->mins + E (G->vr_as_g)->maxs) * 0.5f);
		float speed = 5.0f;
		if (G->vr_as_case == 2.0f)
		{
			move = G->vr_as_side * -36.0f;
		}
		else
		{
			move = (mid - G->vr_as_tip) + (G->vr_as_way * 16.0f);
			speed = G->vr_as_case == 1.0f ? 0.600000024f : 5.0f;
		}
		G->vr_as_glide = qbi::vlen (move) / (speed * cm);
		// localcmd(sprintf("vr_mock_hand_glide %g\nvr_mock_hand_to main %v\n", vr_as_glide, VRGetHandPos(cVR_MainHand) + move));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_g_nl,
		                           G->vr_as_glide,
		                           ((self->handpos * 1.0f) + (self->offhandpos * 0.0f)) + move));
		qc::VR_ET_To (4.0f);
		return;
	}
	if ((G->vr_et_s == 4.0f) && (E (G->vr_as_g)->vr_skewer_p.ofs () == p || t > (G->vr_as_glide + 0.300000012f)))
	{
		int g_ = G->vr_as_g.ofs ();
		float on = ((E (g_)->vr_skewer_p.ofs () == p) && E (g_)->vr_gib) && QCPP_SNE (E (g_)->model, G->string_null);
		float want = (G->vr_as_case == 0.0f) || float (G->vr_as_case == 3.0f);
		if (G->vr_as_case == 0.0f)
		{
			ternary_77521 = qstr::thrown_a_fast_thrust.id ();
		}
		else
		{
			ternary_77521 = G->vr_as_case == 1.0f ? qstr::thrown_a_slow_push.id ()
			                                      : (G->vr_as_case == 2.0f ? qstr::thrown_a_fast_swing_across.id ()
			                                                               : qstr::hanging_a_fast_thrust.id ());
		}
		int what = ternary_77521;
		t0 = on == want && ((G->vr_as_case == 3.0f) || G->vr_as_owned);
		bi::sprintf (qstr::case_g_s_2f_s_his,
		             G->vr_as_case,
		             what,
		             G->vr_as_glide,
		             G->vr_as_owned,
		             on != 0.0f ? qstr::on_the_blade.id () : qstr::not_on_it.id ());
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		G->vr_as_owned = 0.0f;
		if (E (g_)->vr_skewer_p != G->world)
		{
			qc::VR_Skewer_Off (Ent (g_));
		}
		if (QCPP_SNE (E (g_)->model, G->string_null) || E (g_)->vr_gib)
		{
			bi::remove (Ent (g_));
		}
		G->vr_as_g = G->world;
		G->vr_as_case = G->vr_as_case + 1.0f;
		qc::VR_ET_To (G->vr_as_case >= qk::VR_AS_CASES ? 5.0f : 1.0f);
		return;
	}
	if (G->vr_et_s == 5.0f)
	{
		bi::localcmd (qstr::vr_mock_hand_glide_0_nl_3);
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
