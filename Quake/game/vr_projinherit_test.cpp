// vr_projinherit_test.cpp -- the game code of QuakeC's vr_projinherit_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_projinherit_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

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
constexpr int VR_PIT_To = 4508;
constexpr int VR_PIT_End = 4509;
constexpr int VR_PIT_Arm = 4510;
constexpr int VR_PIT_Nail = 4511;
constexpr int VR_PIT_Kept = 4512;
constexpr int VR_PIT_LobbedWant = 4513;
constexpr int VR_PIT_Strafe = 4514;
constexpr int VR_PIT_Forward = 4515;
constexpr int VR_PIT_Flick = 4516;
constexpr int VR_PIT_Mock = 4517;
constexpr int VR_PIT_Flat = 4518;
constexpr int VR_ProjInheritTest_Frame = 4519;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm flat_turn_grenade_kept_1f_u {60730}; // "flat turn: grenade kept %.1f u/s"
constexpr game::StrImm flat_turn_the_hand_swings_2f {60729}; // "flat turn: the hand swings %.2f m/s, reports %.2f m/s, mo..."
constexpr game::StrImm flick_hand_2f_m_s_grenade {60726}; // "flick: hand %.2f m/s, grenade kept %.0f u/s (want %.0f; o..."
constexpr game::StrImm flick_rocket_2f_deg_off_the {60727}; // "flick: rocket %.2f deg off the aim"
constexpr game::StrImm forward_nail_gains_1f_u_s {60724}; // "forward: nail gains %.1f u/s (want %.1f), %.2f deg off th..."
constexpr game::StrImm forward_no_nail_fired {60723}; // "forward: no nail fired"
constexpr game::StrImm forward_rocket_gains_1f_u_s {60725}; // "forward: rocket gains %.1f u/s (want %.1f), %.2f deg off ..."
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_35 {60728}; // "0.35"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm projinherit {60732}; // "projinherit"
constexpr game::StrImm projinherit_flat_turn_vr_handsource_gate {
    60731}; // "projinherit: flat turn, vr_handsource_gate 0: the hand sw..."
constexpr game::StrImm projinherit_hand_2f_m_s_tracked {60717}; // "projinherit: hand %.2f m/s, tracked %g, motion tracked %g\n"
constexpr game::StrImm right_nl {60716}; // "-right\n"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm strafe_grenade_kept_0f_u_s {60721}; // "strafe: grenade kept %.0f u/s of the strafe (want %.0f; o..."
constexpr game::StrImm strafe_nail_2f_deg_off_the {60719}; // "strafe: nail %.2f deg off the aim (want %.2f; speed %.0f)"
constexpr game::StrImm strafe_no_nail_fired {60718}; // "strafe: no nail fired"
constexpr game::StrImm strafe_rocket_2f_deg_off_the {60720}; // "strafe: rocket %.2f deg off the aim (want %.2f)"
constexpr game::StrImm strafe_vr_proj_inherit_rocket_across {60722}; // "strafe: vr_proj_inherit_rocket_across 1: rocket kept %.1f..."
constexpr game::StrImm timed_out_test_g_state_g {60733}; // "timed out: test %g, state %g"
constexpr game::StrImm vr_handsource_gate {60715}; // "vr_handsource_gate"
constexpr game::StrImm vr_mock_swing {60714}; // "vr_mock_swing"
constexpr game::StrImm vr_proj_inherit_rocket_across {52807}; // "vr_proj_inherit_rocket_across"
constexpr game::StrImm vr_projinherit_test {52813}; // "vr_projinherit_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_projinherit_test.qc:31
void VR_PIT_To (float s, float frames)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_To);
	G->vr_pit_s = s;
	G->vr_pit_wait = frames;
	G->vr_pit_t0 = G->time;
}

// vr_projinherit_test.qc:38
void VR_PIT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_End);
	// (cvars set at once: a localcmd waits behind the rest of a run's script)
	bi::cvar_set (qstr::vr_mock_swing, qstr::n0);
	bi::cvar_set (qstr::vr_handsource_gate, qstr::n1);
	if (G->vr_pit_on == 2.0f)
	{
		bi::localcmd (qstr::right_nl);
	}
	bi::cvar_set (qstr::vr_proj_inherit_rocket_across, Str (QI (bi::ftos (G->vr_pit_rocket).bits ())));
	qc::VR_Test_Verdict ();
	G->vr_pit_on = 0.0f;
	bi::cvar_set (qstr::vr_projinherit_test, qstr::n0);
}

// vr_projinherit_test.qc:50
void VR_PIT_Arm (Ent self, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Arm);
	p.set (&qfields::ammo_cells, 100.0f);
	p.set (&qfields::ammo_rockets, 100.0f);
	p.set (&qfields::ammo_nails, 100.0f);
	p.set (&qfields::ammo_shells, 100.0f);
	// if(VRGetWeapon(cVR_MainHand) != WID_NAILGUN)
	if ((self->weapon + (self->weapon2 * 0.0f)) != WID_NAILGUN)
	{
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_NAILGUN, 0.0f, 0.0f);
	}
	qc::VRSetWeaponClip (self, qk::cVR_MainHand, 10.0f);
}

// vr_projinherit_test.qc:61
Ent VR_PIT_Nail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Nail);
	int t1 = I (85969); // (read before written on a path: the VM's slot)
	int e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	while (frame.turn () && (e != G->world.ofs ()))
	{
		int next = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
		// (the test's nail is the one left after)
		if (E (e)->owner == G->self)
		{
			bi::remove (Ent (e));
		}
		e = next;
	}
	qc::W_FireSpikes (qk::cVR_MainHand, 0.0f);
	e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	while (frame.turn ())
	{
		float t0 = e != G->world.ofs ();
		if (QI (t0))
		{
			t1 = QI (E (e)->owner != G->self);
		}
		if (!(t0 && QF (t1)))
			break;
		e = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
	}
	return Ent (e);
}

// vr_projinherit_test.qc:77
glm::vec3 VR_PIT_Kept (Ent self, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Kept);
	bi::makevectors (qc::VRGetWeaponFireRot (self, qk::cVR_MainHand));
	glm::vec3 base = G->v_forward * 600.0f;
	if (!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))
	{
		base = base + (G->v_up * 200.0f);
	}
	return E (g_)->velocity - base;
}

// vr_projinherit_test.qc:86
glm::vec3 VR_PIT_LobbedWant (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_LobbedWant);
	if (!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))
	{
		return qk::VEC_ORIGIN;
	}
	glm::vec3 hv = qc::VR_HandMotionTracked (self, qk::cVR_MainHand) != 0.0f
	                   ? (self->handvel * 1.0f) + (self->offhandvel * 0.0f)
	                   : qk::VEC_ORIGIN;
	glm::vec3 aim = qc::VRGetWeaponFireRotFwd (self, qk::cVR_MainHand);
	glm::vec3 va = aim * qdot (self->velocity, aim);
	glm::vec3 v3 = va * qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_along);
	v3 = v3 + ((self->velocity - va) * qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_across));
	float t3 = qc::VRMetersToUnits ();
	return v3 + (hv * (t3 * qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_hand)));
}

// vr_projinherit_test.qc:97
void VR_PIT_Strafe (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Strafe);
	const Ent self = game::self ();
	qc::VR_PIT_Arm (self, p);
	bi::makevectors (qc::VRGetWeaponFireRot (self, qk::cVR_MainHand));
	glm::vec3 fwd = G->v_forward;
	glm::vec3 right = G->v_right;
	right.z = 0.0f;
	right = qbi::normalize (right);
	glm::vec3 vel0 = E (p)->velocity;
	p.set (&qfields::velocity, right * qk::VR_PIT_STRAFE);
	int t0 = QI (qbi::vlen ((self->handvel * 1.0f) + (self->offhandvel * 0.0f)));
	float t4 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED));
	F (OFS_RETURN) = qc::VR_HandMotionTracked (p, qk::cVR_MainHand);
	qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::projinherit_hand_2f_m_s_tracked, t0, t4, F (OFS_RETURN)).bits ())));
	int n = qc::VR_PIT_Nail ().ofs ();
	if (n == G->world.ofs ())
	{
		qc::VR_Test_Check (0.0f, qstr::strafe_no_nail_fired);
	}
	else
	{
		float dn = qc::VR_DegreesBetween (E (n)->velocity, fwd);
		float wn = ((qbi::cvar_hget (G->cvarh_vr_proj_inherit_fast_across) * qk::VR_PIT_STRAFE) / qk::VR_PIT_NAILSPEED) *
		           57.2957802f;
		t0 = QI (qbi::fabs (dn - wn) <= 0.200000003f);
		F (OFS_RETURN) = qbi::vlen (E (n)->velocity);
		bi::sprintf (qstr::strafe_nail_2f_deg_off_the, dn, wn, F (OFS_RETURN));
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		bi::remove (Ent (n));
	}
	int r = qc::VR_FireRocketMissile (qk::cVR_MainHand).ofs ();
	float dr = qc::VR_DegreesBetween (E (r)->velocity, fwd);
	float wr = ((qbi::cvar_hget (G->cvarh_vr_proj_inherit_rocket_across) * qk::VR_PIT_STRAFE) / 1000.0f) * 57.2957802f;
	t0 = QI (qbi::fabs (dr - wr) <= qk::VR_PIT_AIM_DEG);
	bi::sprintf (qstr::strafe_rocket_2f_deg_off_the, dr, wr);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (r));
	int g_ = qc::VR_FireGrenadeMissile (qk::cVR_MainHand).ofs ();
	glm::vec3 kept = qc::VR_PIT_Kept (self, Ent (g_));
	glm::vec3 want = qc::VR_PIT_LobbedWant (self);
	t0 = QI (qbi::vlen (kept - want) <= qk::VR_PIT_SPREAD);
	if (t0)
	{
		t4 = qdot (kept, right);
		t4 = qbi::fabs (t4 - (qk::VR_PIT_STRAFE * qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_across))) <=
		     qk::VR_PIT_SPREAD;
	}
	t0 = QI (QF (t0) && t4);
	t4 = qdot (kept, right);
	float t5 = qdot (want, right);
	F (OFS_RETURN) = qbi::vlen (kept - want);
	bi::sprintf (qstr::strafe_grenade_kept_0f_u_s, t4, t5, F (OFS_RETURN));
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (g_));
	bi::cvar_set (qstr::vr_proj_inherit_rocket_across, qstr::n1);
	r = qc::VR_FireRocketMissile (qk::cVR_MainHand).ofs ();
	float side = qdot (E (r)->velocity - (fwd * 1000.0f), right);
	t0 = QI (qbi::fabs (side - qk::VR_PIT_STRAFE) <= 1.0f);
	bi::sprintf (qstr::strafe_vr_proj_inherit_rocket_across, side);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (r));
	bi::cvar_set (qstr::vr_proj_inherit_rocket_across, Str (QI (bi::ftos (G->vr_pit_rocket).bits ())));
	p.set (&qfields::velocity, vel0);
}

// vr_projinherit_test.qc:147
void VR_PIT_Forward (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Forward);
	int t0;
	qc::VR_PIT_Arm (game::self (), p);
	glm::vec3 fwd = qc::VRGetWeaponFireRotFwd (game::self (), qk::cVR_MainHand);
	glm::vec3 vel0 = E (p)->velocity;
	p.set (&qfields::velocity, qk::VEC_ORIGIN);
	// (its own speed: the launch is not exactly VR_PIT_NAILSPEED)
	int n0 = qc::VR_PIT_Nail ().ofs ();
	float base = n0 != G->world.ofs () ? qbi::vlen (E (n0)->velocity) : qk::VR_PIT_NAILSPEED;
	if (n0 != G->world.ofs ())
	{
		bi::remove (Ent (n0));
	}
	p.set (&qfields::velocity, fwd * qk::VR_PIT_STRAFE);
	int n = qc::VR_PIT_Nail ().ofs ();
	if (n == G->world.ofs ())
	{
		qc::VR_Test_Check (0.0f, qstr::forward_no_nail_fired);
	}
	else
	{
		float gn = qdot (E (n)->velocity - (fwd * base), fwd);
		float wn = qk::VR_PIT_STRAFE * qbi::cvar_hget (G->cvarh_vr_proj_inherit_fast_along);
		float dn = qc::VR_DegreesBetween (E (n)->velocity, fwd);
		t0 = QI ((qbi::fabs (gn - wn) <= 1.0f) && (dn <= 0.200000003f));
		bi::sprintf (qstr::forward_nail_gains_1f_u_s, gn, wn, dn);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		bi::remove (Ent (n));
	}
	int r = qc::VR_FireRocketMissile (qk::cVR_MainHand).ofs ();
	float gr = qdot (E (r)->velocity - (fwd * 1000.0f), fwd);
	float wr = qk::VR_PIT_STRAFE * qbi::cvar_hget (G->cvarh_vr_proj_inherit_rocket_along);
	float dr = qc::VR_DegreesBetween (E (r)->velocity, fwd);
	t0 = QI ((qbi::fabs (gr - wr) <= 1.0f) && (dr <= 0.200000003f));
	bi::sprintf (qstr::forward_rocket_gains_1f_u_s, gr, wr, dr);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (r));
	p.set (&qfields::velocity, vel0);
}

// vr_projinherit_test.qc:183
void VR_PIT_Flick (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Flick);
	const Ent self = game::self ();
	qc::VR_PIT_Arm (self, p);
	glm::vec3 vel0 = E (p)->velocity;
	p.set (&qfields::velocity, qk::VEC_ORIGIN);
	// vector hv = VRGetHandVel(cVR_MainHand);
	glm::vec3 hv = (self->handvel * 1.0f) + (self->offhandvel * 0.0f);
	glm::vec3 fwd = qc::VRGetWeaponFireRotFwd (self, qk::cVR_MainHand);
	int g_ = qc::VR_FireGrenadeMissile (qk::cVR_MainHand).ofs ();
	glm::vec3 kept = qc::VR_PIT_Kept (self, Ent (g_));
	glm::vec3 want = qc::VR_PIT_LobbedWant (self);
	int t0 = QI (qc::VR_HandMotionTracked (p, qk::cVR_MainHand));
	float t1 = (QF (t0) != 0.0f) && (qbi::vlen (kept - want) <= qk::VR_PIT_SPREAD);
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = qbi::vlen (want);
		float t90 = qc::VRMetersToUnits ();
		t1 = t1 >= (((qk::VR_PIT_SWING * t90) * qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_hand)) * 0.899999976f);
	}
	t0 = QI (QF (t0) && t1);
	t1 = qbi::vlen (hv);
	float t2 = qbi::vlen (kept);
	float t3 = qbi::vlen (want);
	F (OFS_RETURN) = qbi::vlen (kept - want);
	bi::sprintf (qstr::flick_hand_2f_m_s_grenade, t1, t2, t3, F (OFS_RETURN));
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (g_));
	int r = qc::VR_FireRocketMissile (qk::cVR_MainHand).ofs ();
	float dr = qc::VR_DegreesBetween (E (r)->velocity, fwd);
	t0 = QI (dr <= qk::VR_PIT_AIM_DEG);
	bi::sprintf (qstr::flick_rocket_2f_deg_off_the, dr);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (r));
	p.set (&qfields::velocity, vel0);
}

// vr_projinherit_test.qc:206
void VR_PIT_Mock (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Mock);
	const Ent self = game::self ();
	if (G->vr_pit_s == 0.0f)
	{
		qc::VR_PIT_Strafe (p);
		qc::VR_PIT_Forward (p);
		bi::cvar_set (qstr::vr_mock_swing, qstr::n0_35);
		qc::VR_PIT_To (1.0f, 2.0f);
		return;
	}
	if (G->vr_pit_s == 1.0f)
	{
		// if(vlen(VRGetHandVel(cVR_MainHand)) >= VR_PIT_SWING)
		if (qbi::vlen ((self->handvel * 1.0f) + (self->offhandvel * 0.0f)) >= qk::VR_PIT_SWING)
		{
			qc::VR_PIT_Flick (p);
			qc::VR_PIT_End ();
		}
	}
}

// vr_projinherit_test.qc:227
void VR_PIT_Flat (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Flat);
	const Ent self = game::self ();
	// vector rel = VRGetHandPos(cVR_MainHand) - p.origin;
	glm::vec3 rel = ((self->handpos * 1.0f) + (self->offhandpos * 0.0f)) - E (p)->origin;
	// m/s, from its places
	F (OFS_RETURN) = qbi::vlen (rel - G->vr_pit_rel);
	F (OFS_PARM0) = 0.00100000005f;
	F (OFS_PARM1) = G->time - G->vr_pit_relt;
	float t0 = F (OFS_RETURN);
	QCPP_BUILTIN (329619, 2, 58); // max
	t0 = t0 / F (OFS_RETURN);
	float swing = t0 / qc::VRMetersToUnits ();
	G->vr_pit_rel = rel;
	G->vr_pit_relt = G->time;
	if (G->vr_pit_s <= 1.0f)
	{
		G->vr_pit_n = swing >= qk::VR_PIT_SWING ? G->vr_pit_n + 1.0f : 0.0f;
		if (G->vr_pit_n < 3.0f)
		{
			return;
		}
		qc::VR_PIT_Arm (self, p);
		glm::vec3 vel0 = E (p)->velocity;
		p.set (&qfields::velocity, qk::VEC_ORIGIN);
		// vector hv = VRGetHandVel(cVR_MainHand);
		glm::vec3 hv = (self->handvel * 1.0f) + (self->offhandvel * 0.0f);
		t0 = !qc::VR_HandMotionTracked (p, qk::cVR_MainHand) && qbi::vlen (hv) < 0.00999999978f;
		float t1 = qbi::vlen (hv);
		float t5 = qc::VR_HandMotionTracked (p, qk::cVR_MainHand);
		bi::sprintf (qstr::flat_turn_the_hand_swings_2f,
		             swing,
		             t1,
		             t5,
		             float (!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int g_ = qc::VR_FireGrenadeMissile (qk::cVR_MainHand).ofs ();
		glm::vec3 kept = qc::VR_PIT_Kept (self, Ent (g_));
		t0 = qbi::vlen (kept) <= qk::VR_PIT_SPREAD;
		F (OFS_RETURN) = qbi::vlen (kept);
		bi::sprintf (qstr::flat_turn_grenade_kept_1f_u, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::remove (Ent (g_));
		p.set (&qfields::velocity, vel0);
		bi::cvar_set (qstr::vr_handsource_gate, qstr::n0);
		qc::VR_PIT_To (2.0f, 4.0f);
		return;
	}
	if (G->vr_pit_s == 2.0f)
	{
		t0 = qbi::vlen ((self->handvel * 1.0f) + (self->offhandvel * 0.0f));
		float t90 = qc::VR_HandMotionTracked (p, qk::cVR_MainHand);
		qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::projinherit_flat_turn_vr_handsource_gate, swing, t0, t90).bits ())));
		qc::VR_PIT_End ();
	}
}

// vr_projinherit_test.qc:264
void VR_ProjInheritTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ProjInheritTest_Frame);
	float ask = qbi::cvar_hget (G->cvarh_vr_projinherit_test);
	if (!QI (ask))
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	if (G->vr_pit_on != ask)
	{
		qc::VR_Test_Begin (qstr::projinherit);
		G->vr_pit_on = ask;
		G->vr_pit_rocket = qbi::cvar_hget (G->cvarh_vr_proj_inherit_rocket_across);
		// vr_pit_rel = VRGetHandPos(cVR_MainHand) - p.origin;
		glm::vec3 v4 = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
		G->vr_pit_rel = v4 - E (p)->origin;
		G->vr_pit_relt = G->time;
		qc::VR_PIT_To (0.0f, 2.0f);
	}
	if (G->vr_pit_wait > 0.0f)
	{
		G->vr_pit_wait = G->vr_pit_wait - 1.0f;
		return;
	}
	if ((G->time - G->vr_pit_t0) > qk::VR_PIT_GIVEUP)
	{
		bi::sprintf (qstr::timed_out_test_g_state_g, ask, G->vr_pit_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_PIT_End ();
		return;
	}
	// (the hands' getters and the guns read self)
	const SelfScope selfScope {Ent (p)};
	if (ask == 1.0f)
	{
		qc::VR_PIT_Mock (Ent (p));
	}
	else if (ask == 2.0f)
	{
		qc::VR_PIT_Flat (Ent (p));
	}
	else
	{
		qc::VR_PIT_End ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
