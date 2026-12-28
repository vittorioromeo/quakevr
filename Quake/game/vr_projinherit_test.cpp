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
	// vr_pit_s = s;
	G->vr_pit_s = s;
	// vr_pit_wait = frames;
	G->vr_pit_wait = frames;
	// vr_pit_t0 = time;
	G->vr_pit_t0 = G->time;
	// };
}

// vr_projinherit_test.qc:38
void VR_PIT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_End);
	// cvar_set("vr_mock_swing", "0"); // (cvars set at once: a localcmd waits behind the rest of a run's script)
	bi::cvar_set (qstr::vr_mock_swing, qstr::n0);
	// cvar_set("vr_handsource_gate", "1");
	bi::cvar_set (qstr::vr_handsource_gate, qstr::n1);
	// if(vr_pit_on == 2) { localcmd("-right\n"); }
	if (G->vr_pit_on == 2.0f)
	{
		bi::localcmd (qstr::right_nl);
	}
	// cvar_set("vr_proj_inherit_rocket_across", ftos(vr_pit_rocket));
	bi::cvar_set (qstr::vr_proj_inherit_rocket_across, Str (QI (bi::ftos (G->vr_pit_rocket).bits ())));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_pit_on = 0;
	G->vr_pit_on = 0.0f;
	// cvar_set("vr_projinherit_test", "0");
	bi::cvar_set (qstr::vr_projinherit_test, qstr::n0);
	// };
}

// vr_projinherit_test.qc:50
void VR_PIT_Arm (Ent self, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Arm);
	int t0;
	// p.ammo_shells = p.ammo_nails = p.ammo_rockets = p.ammo_cells = 100;
	p.set (&qfields::ammo_cells, 100.0f);
	p.set (&qfields::ammo_rockets, 100.0f);
	p.set (&qfields::ammo_nails, 100.0f);
	p.set (&qfields::ammo_shells, 100.0f);
	// if(VRGetWeapon(cVR_MainHand) != WID_NAILGUN)
	t0 = QI (self->weapon);
	if ((QF (t0) + (self->weapon2 * 0.0f)) != 6.0f)
	{
		// VRGiveEntWeapon(p, cVR_MainHand, WID_NAILGUN, 0, 0);
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 6.0f, 0.0f, 0.0f);
	}
	// VRSetWeaponClip(cVR_MainHand, 10);
	qc::VRSetWeaponClip (self, qk::cVR_MainHand, 10.0f);
	// };
}

// vr_projinherit_test.qc:61
Ent VR_PIT_Nail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Nail);
	float t0;
	int t1 = I (85969); // (read before written on a path: the VM's slot)
	int e, next;
	// entity e = find(world, classname, "spike");
	e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	// while(e != world)
	for (;;)
	{
		frame.loop ();
		if (!(e != G->world.ofs ()))
			break;
		// entity next = find(e, classname, "spike");
		next = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
		// if(e.owner == self) { remove(e); } // (the test's nail is the one left after)
		if (E (e)->owner == G->self)
		{
			bi::remove (Ent (e));
		}
		// e = next;
		e = next;
	}
	// }
	// W_FireSpikes(cVR_MainHand, 0);
	qc::W_FireSpikes (qk::cVR_MainHand, 0.0f);
	// e = find(world, classname, "spike");
	e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	// while(e != world && e.owner != self) { e = find(e, classname, "spike"); }
	for (;;)
	{
		frame.loop ();
		t0 = e != G->world.ofs ();
		if (QI (t0))
		{
			t1 = QI (E (e)->owner != G->self);
		}
		if (!(t0 && QF (t1)))
			break;
		e = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
	}
	// return e;
	return Ent (e);
}

// vr_projinherit_test.qc:77
glm::vec3 VR_PIT_Kept (Ent self, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Kept);
	glm::vec3 base;
	// makevectors(VRGetWeaponFireRot(cVR_MainHand));
	bi::makevectors (qc::VRGetWeaponFireRot (self, qk::cVR_MainHand));
	// vector base = v_forward * 600;
	base = G->v_forward * 600.0f;
	// if(!VRHandsTracked(self)) { base += v_up * 200; }
	if (!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))
	{
		base = base + (G->v_up * 200.0f);
	}
	// return g.velocity - base;
	return E (g_)->velocity - base;
}

// vr_projinherit_test.qc:86
glm::vec3 VR_PIT_LobbedWant (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_LobbedWant);
	float t3;
	glm::vec3 hv, ternary, aim, va, v3, v4;
	// if(!VRHandsTracked(self)) { return VEC_ORIGIN; }
	if (!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))
	{
		return qk::VEC_ORIGIN;
	}
	// vector hv = VR_HandMotionTracked(self, cVR_MainHand) ? VRGetHandVel(cVR_MainHand) : VEC_ORIGIN;
	t3 = qc::VR_HandMotionTracked (self, qk::cVR_MainHand) != 0.0f;
	if (QI (t3))
	{
		ternary = (self->handvel * 1.0f) + (self->offhandvel * 0.0f);
	}
	else
	{
		ternary = qk::VEC_ORIGIN;
	}
	hv = ternary;
	// vector aim = VRGetWeaponFireRotFwd(cVR_MainHand);
	aim = qc::VRGetWeaponFireRotFwd (self, qk::cVR_MainHand);
	// vector va = aim * (self.velocity * aim);
	va = aim * qdot (self->velocity, aim);
	// return va * cvar_hget(cvarh_vr_proj_inherit_lobbed_along) + (self.velocity - va) * cvar_hget(cvarh_vr_proj_inherit_lobbed_across) +
	v3 = va * qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_along);
	v4 = self->velocity - va;
	v4 = v4 * qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_across);
	v3 = v3 + v4;
	// hv * (VRMetersToUnits() * cvar_hget(cvarh_vr_proj_inherit_lobbed_hand));
	t3 = qc::VRMetersToUnits ();
	t3 = t3 * qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_hand);
	return v3 + (hv * t3);
}

// vr_projinherit_test.qc:97
void VR_PIT_Strafe (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Strafe);
	const Ent self = game::self ();
	float dn, wn, dr, wr, side, t4, t5;
	int n, r, g_, t0;
	glm::vec3 fwd, right, vel0, kept, want;
	// VR_PIT_Arm(p);
	qc::VR_PIT_Arm (self, p);
	// makevectors(VRGetWeaponFireRot(cVR_MainHand));
	bi::makevectors (qc::VRGetWeaponFireRot (self, qk::cVR_MainHand));
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector right = v_right;
	right = G->v_right;
	// right_z = 0;
	right.z = 0.0f;
	// right = normalize(right);
	right = qbi::normalize (right);
	// vector vel0 = p.velocity;
	vel0 = E (p)->velocity;
	// p.velocity = right * VR_PIT_STRAFE;
	p.set (&qfields::velocity, right * qk::VR_PIT_STRAFE);
	// VR_Test_Print(sprintf("projinherit: hand %.2f m/s, tracked %g, motion tracked %g\n", vlen(VRGetHandVel(cVR_MainHand)),
	// VRHandsTracked(p), VR_HandMotionTracked(p, cVR_MainHand)));
	t0 = QI (qbi::vlen ((self->handvel * 1.0f) + (self->offhandvel * 0.0f)));
	t4 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED));
	F (OFS_RETURN) = qc::VR_HandMotionTracked (p, qk::cVR_MainHand);
	qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::projinherit_hand_2f_m_s_tracked, t0, t4, F (OFS_RETURN)).bits ())));
	// entity n = VR_PIT_Nail();
	n = qc::VR_PIT_Nail ().ofs ();
	// if(n == world)
	if (n == G->world.ofs ())
	{
		// VR_Test_Check(FALSE, "strafe: no nail fired");
		qc::VR_Test_Check (0.0f, qstr::strafe_no_nail_fired);
		// else
		// float dn = VR_DegreesBetween(n.velocity, fwd);
	}
	else
	{
		dn = qc::VR_DegreesBetween (E (n)->velocity, fwd);
		// float wn = cvar_hget(cvarh_vr_proj_inherit_fast_across) * VR_PIT_STRAFE / VR_PIT_NAILSPEED * 57.29578;
		wn = ((qbi::cvar_hget (G->cvarh_vr_proj_inherit_fast_across) * qk::VR_PIT_STRAFE) / qk::VR_PIT_NAILSPEED) *
		     57.2957802f;
		// VR_Test_Check(fabs(dn - wn) <= 0.2, sprintf("strafe: nail %.2f deg off the aim (want %.2f; speed %.0f)", dn, wn, vlen(n.velocity)));
		t0 = QI (qbi::fabs (dn - wn) <= 0.200000003f);
		F (OFS_RETURN) = qbi::vlen (E (n)->velocity);
		bi::sprintf (qstr::strafe_nail_2f_deg_off_the, dn, wn, F (OFS_RETURN));
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// remove(n);
		bi::remove (Ent (n));
		// entity r = VR_FireRocketMissile(cVR_MainHand);
	}
	r = qc::VR_FireRocketMissile (qk::cVR_MainHand).ofs ();
	// float dr = VR_DegreesBetween(r.velocity, fwd);
	dr = qc::VR_DegreesBetween (E (r)->velocity, fwd);
	// float wr = cvar_hget(cvarh_vr_proj_inherit_rocket_across) * VR_PIT_STRAFE / 1000 * 57.29578;
	wr = ((qbi::cvar_hget (G->cvarh_vr_proj_inherit_rocket_across) * qk::VR_PIT_STRAFE) / 1000.0f) * 57.2957802f;
	// VR_Test_Check(fabs(dr - wr) <= VR_PIT_AIM_DEG, sprintf("strafe: rocket %.2f deg off the aim (want %.2f)", dr, wr));
	t0 = QI (qbi::fabs (dr - wr) <= qk::VR_PIT_AIM_DEG);
	bi::sprintf (qstr::strafe_rocket_2f_deg_off_the, dr, wr);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// remove(r);
	bi::remove (Ent (r));
	// entity g = VR_FireGrenadeMissile(cVR_MainHand);
	g_ = qc::VR_FireGrenadeMissile (qk::cVR_MainHand).ofs ();
	// vector kept = VR_PIT_Kept(g);
	kept = qc::VR_PIT_Kept (self, Ent (g_));
	// vector want = VR_PIT_LobbedWant();
	want = qc::VR_PIT_LobbedWant (self);
	// VR_Test_Check(vlen(kept - want) <= VR_PIT_SPREAD && fabs(kept * right - VR_PIT_STRAFE * cvar_hget(cvarh_vr_proj_inherit_lobbed_across)) <= VR_PIT_SPREAD,
	t0 = QI (qbi::vlen (kept - want) <= qk::VR_PIT_SPREAD);
	if (t0)
	{
		t4 = qdot (kept, right);
		t4 = qbi::fabs (t4 - (qk::VR_PIT_STRAFE * qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_across))) <=
		     qk::VR_PIT_SPREAD;
	}
	t0 = QI (QF (t0) && t4);
	// sprintf("strafe: grenade kept %.0f u/s of the strafe (want %.0f; off by %.1f)", kept * right, want * right,
	t4 = qdot (kept, right);
	t5 = qdot (want, right);
	// vlen(kept - want)));
	F (OFS_RETURN) = qbi::vlen (kept - want);
	bi::sprintf (qstr::strafe_grenade_kept_0f_u_s, t4, t5, F (OFS_RETURN));
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// remove(g);
	bi::remove (Ent (g_));
	// cvar_set("vr_proj_inherit_rocket_across", "1");
	bi::cvar_set (qstr::vr_proj_inherit_rocket_across, qstr::n1);
	// r = VR_FireRocketMissile(cVR_MainHand);
	r = qc::VR_FireRocketMissile (qk::cVR_MainHand).ofs ();
	// float side = (r.velocity - fwd * 1000) * right;
	side = qdot (E (r)->velocity - (fwd * 1000.0f), right);
	// VR_Test_Check(fabs(side - VR_PIT_STRAFE) <= 1, sprintf("strafe: vr_proj_inherit_rocket_across 1: rocket kept %.1f u/s", side));
	t0 = QI (qbi::fabs (side - qk::VR_PIT_STRAFE) <= 1.0f);
	bi::sprintf (qstr::strafe_vr_proj_inherit_rocket_across, side);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// remove(r);
	bi::remove (Ent (r));
	// cvar_set("vr_proj_inherit_rocket_across", ftos(vr_pit_rocket));
	bi::cvar_set (qstr::vr_proj_inherit_rocket_across, Str (QI (bi::ftos (G->vr_pit_rocket).bits ())));
	// p.velocity = vel0;
	p.set (&qfields::velocity, vel0);
	// };
}

// vr_projinherit_test.qc:147
void VR_PIT_Forward (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Forward);
	float base, ternary, gn, wn, dn, gr, wr, dr;
	int n0, n, r, t0;
	glm::vec3 fwd, vel0;
	// VR_PIT_Arm(p);
	qc::VR_PIT_Arm (game::self (), p);
	// vector fwd = VRGetWeaponFireRotFwd(cVR_MainHand);
	fwd = qc::VRGetWeaponFireRotFwd (game::self (), qk::cVR_MainHand);
	// vector vel0 = p.velocity;
	vel0 = E (p)->velocity;
	// p.velocity = VEC_ORIGIN;
	p.set (&qfields::velocity, qk::VEC_ORIGIN);
	// entity n0 = VR_PIT_Nail(); // (its own speed: the launch is not exactly VR_PIT_NAILSPEED)
	n0 = qc::VR_PIT_Nail ().ofs ();
	// float base = n0 != world ? vlen(n0.velocity) : VR_PIT_NAILSPEED;
	if (n0 != G->world.ofs ())
	{
		t0 = QI (qbi::vlen (E (n0)->velocity));
		ternary = QF (t0);
	}
	else
	{
		ternary = qk::VR_PIT_NAILSPEED;
	}
	base = ternary;
	// if(n0 != world) { remove(n0); }
	if (n0 != G->world.ofs ())
	{
		bi::remove (Ent (n0));
	}
	// p.velocity = fwd * VR_PIT_STRAFE;
	p.set (&qfields::velocity, fwd * qk::VR_PIT_STRAFE);
	// entity n = VR_PIT_Nail();
	n = qc::VR_PIT_Nail ().ofs ();
	// if(n == world)
	if (n == G->world.ofs ())
	{
		// VR_Test_Check(FALSE, "forward: no nail fired");
		qc::VR_Test_Check (0.0f, qstr::forward_no_nail_fired);
		// else
		// float gn = (n.velocity - fwd * base) * fwd;
	}
	else
	{
		gn = qdot (E (n)->velocity - (fwd * base), fwd);
		// float wn = VR_PIT_STRAFE * cvar_hget(cvarh_vr_proj_inherit_fast_along);
		wn = qk::VR_PIT_STRAFE * qbi::cvar_hget (G->cvarh_vr_proj_inherit_fast_along);
		// float dn = VR_DegreesBetween(n.velocity, fwd);
		dn = qc::VR_DegreesBetween (E (n)->velocity, fwd);
		// VR_Test_Check(fabs(gn - wn) <= 1 && dn <= 0.2,
		t0 = QI (qbi::fabs (gn - wn) <= 1.0f);
		t0 = QI (QF (t0) && (dn <= 0.200000003f));
		// sprintf("forward: nail gains %.1f u/s (want %.1f), %.2f deg off the aim", gn, wn, dn));
		bi::sprintf (qstr::forward_nail_gains_1f_u_s, gn, wn, dn);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// remove(n);
		bi::remove (Ent (n));
		// entity r = VR_FireRocketMissile(cVR_MainHand);
	}
	r = qc::VR_FireRocketMissile (qk::cVR_MainHand).ofs ();
	// float gr = (r.velocity - fwd * 1000) * fwd;
	gr = qdot (E (r)->velocity - (fwd * 1000.0f), fwd);
	// float wr = VR_PIT_STRAFE * cvar_hget(cvarh_vr_proj_inherit_rocket_along);
	wr = qk::VR_PIT_STRAFE * qbi::cvar_hget (G->cvarh_vr_proj_inherit_rocket_along);
	// float dr = VR_DegreesBetween(r.velocity, fwd);
	dr = qc::VR_DegreesBetween (E (r)->velocity, fwd);
	// VR_Test_Check(fabs(gr - wr) <= 1 && dr <= 0.2,
	t0 = QI (qbi::fabs (gr - wr) <= 1.0f);
	t0 = QI (QF (t0) && (dr <= 0.200000003f));
	// sprintf("forward: rocket gains %.1f u/s (want %.1f), %.2f deg off the aim", gr, wr, dr));
	bi::sprintf (qstr::forward_rocket_gains_1f_u_s, gr, wr, dr);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// remove(r);
	bi::remove (Ent (r));
	// p.velocity = vel0;
	p.set (&qfields::velocity, vel0);
	// };
}

// vr_projinherit_test.qc:183
void VR_PIT_Flick (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Flick);
	const Ent self = game::self ();
	float dr, t1, t2, t3;
	int g_, r, t0;
	glm::vec3 vel0, hv, fwd, kept, want;
	// VR_PIT_Arm(p);
	qc::VR_PIT_Arm (self, p);
	// vector vel0 = p.velocity;
	vel0 = E (p)->velocity;
	// p.velocity = VEC_ORIGIN;
	p.set (&qfields::velocity, qk::VEC_ORIGIN);
	// vector hv = VRGetHandVel(cVR_MainHand);
	hv = (self->handvel * 1.0f) + (self->offhandvel * 0.0f);
	// vector fwd = VRGetWeaponFireRotFwd(cVR_MainHand);
	fwd = qc::VRGetWeaponFireRotFwd (self, qk::cVR_MainHand);
	// entity g = VR_FireGrenadeMissile(cVR_MainHand);
	g_ = qc::VR_FireGrenadeMissile (qk::cVR_MainHand).ofs ();
	// vector kept = VR_PIT_Kept(g);
	kept = qc::VR_PIT_Kept (self, Ent (g_));
	// vector want = VR_PIT_LobbedWant();
	want = qc::VR_PIT_LobbedWant (self);
	// VR_Test_Check(VR_HandMotionTracked(p, cVR_MainHand) && vlen(kept - want) <= VR_PIT_SPREAD &&
	t0 = QI (qc::VR_HandMotionTracked (p, qk::cVR_MainHand));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = qbi::vlen (kept - want) <= qk::VR_PIT_SPREAD;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		// vlen(want) >= VR_PIT_SWING * VRMetersToUnits() * cvar_hget(cvarh_vr_proj_inherit_lobbed_hand) * 0.9,
		t1 = qbi::vlen (want);
		F (OFS_RETURN) = qc::VRMetersToUnits ();
		t2 = qk::VR_PIT_SWING * F (OFS_RETURN);
		t2 = t2 * qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_hand);
		t1 = t1 >= (t2 * 0.899999976f);
	}
	t0 = QI (QF (t0) && t1);
	// sprintf("flick: hand %.2f m/s, grenade kept %.0f u/s (want %.0f; off by %.1f)", vlen(hv), vlen(kept), vlen(want),
	t1 = qbi::vlen (hv);
	t2 = qbi::vlen (kept);
	// vlen(kept - want)));
	t3 = qbi::vlen (want);
	F (OFS_RETURN) = qbi::vlen (kept - want);
	bi::sprintf (qstr::flick_hand_2f_m_s_grenade, t1, t2, t3, F (OFS_RETURN));
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// remove(g);
	bi::remove (Ent (g_));
	// entity r = VR_FireRocketMissile(cVR_MainHand);
	r = qc::VR_FireRocketMissile (qk::cVR_MainHand).ofs ();
	// float dr = VR_DegreesBetween(r.velocity, fwd);
	dr = qc::VR_DegreesBetween (E (r)->velocity, fwd);
	// VR_Test_Check(dr <= VR_PIT_AIM_DEG, sprintf("flick: rocket %.2f deg off the aim", dr));
	t0 = QI (dr <= qk::VR_PIT_AIM_DEG);
	bi::sprintf (qstr::flick_rocket_2f_deg_off_the, dr);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// remove(r);
	bi::remove (Ent (r));
	// p.velocity = vel0;
	p.set (&qfields::velocity, vel0);
	// };
}

// vr_projinherit_test.qc:206
void VR_PIT_Mock (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Mock);
	const Ent self = game::self ();
	// if(vr_pit_s == 0)
	if (G->vr_pit_s == 0.0f)
	{
		// VR_PIT_Strafe(p);
		qc::VR_PIT_Strafe (p);
		// VR_PIT_Forward(p);
		qc::VR_PIT_Forward (p);
		// cvar_set("vr_mock_swing", "0.35");
		bi::cvar_set (qstr::vr_mock_swing, qstr::n0_35);
		// VR_PIT_To(1, 2);
		qc::VR_PIT_To (1.0f, 2.0f);
		// };
		return;
	}
	// else if(vr_pit_s == 1)
	if (G->vr_pit_s == 1.0f)
	{
		// if(vlen(VRGetHandVel(cVR_MainHand)) >= VR_PIT_SWING)
		if (qbi::vlen ((self->handvel * 1.0f) + (self->offhandvel * 0.0f)) >= qk::VR_PIT_SWING)
		{
			// VR_PIT_Flick(p);
			qc::VR_PIT_Flick (p);
			// VR_PIT_End();
			qc::VR_PIT_End ();
		}
		// };
	}
}

// vr_projinherit_test.qc:227
void VR_PIT_Flat (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PIT_Flat);
	const Ent self = game::self ();
	float t1 = F (77516); // (read before written on a path: the VM's slot)
	float swing, ternary, t0, t5;
	int g_;
	glm::vec3 rel, vel0, hv, kept, v4;
	// vector rel = VRGetHandPos(cVR_MainHand) - p.origin;
	v4 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	rel = v4 - E (p)->origin;
	// float swing = vlen(rel - vr_pit_rel) / max(0.001, time - vr_pit_relt) / VRMetersToUnits(); // m/s, from its places
	F (OFS_RETURN) = qbi::vlen (rel - G->vr_pit_rel);
	F (OFS_PARM0) = 0.00100000005f;
	F (OFS_PARM1) = G->time - G->vr_pit_relt;
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (329619, 2, 58); // max
	t0 = t0 / F (OFS_RETURN);
	swing = t0 / qc::VRMetersToUnits ();
	// vr_pit_rel = rel;
	G->vr_pit_rel = rel;
	// vr_pit_relt = time;
	G->vr_pit_relt = G->time;
	// if(vr_pit_s <= 1)
	if (G->vr_pit_s <= 1.0f)
	{
		// vr_pit_n = swing >= VR_PIT_SWING ? vr_pit_n + 1 : 0;
		if (swing >= qk::VR_PIT_SWING)
		{
			ternary = G->vr_pit_n + 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_pit_n = ternary;
		// if(vr_pit_n < 3)
		if (G->vr_pit_n < 3.0f)
		{
			// return;
			return;
		}
		// VR_PIT_Arm(p);
		qc::VR_PIT_Arm (self, p);
		// vector vel0 = p.velocity;
		vel0 = E (p)->velocity;
		// p.velocity = VEC_ORIGIN;
		p.set (&qfields::velocity, qk::VEC_ORIGIN);
		// vector hv = VRGetHandVel(cVR_MainHand);
		hv = (self->handvel * 1.0f) + (self->offhandvel * 0.0f);
		// VR_Test_Check(!VR_HandMotionTracked(p, cVR_MainHand) && vlen(hv) < 0.01,
		t0 = !qc::VR_HandMotionTracked (p, qk::cVR_MainHand) && qbi::vlen (hv) < 0.00999999978f;
		// vlen(hv), VR_HandMotionTracked(p, cVR_MainHand), VRHandsTracked(p)));
		t1 = qbi::vlen (hv);
		t5 = qc::VR_HandMotionTracked (p, qk::cVR_MainHand);
		bi::sprintf (qstr::flat_turn_the_hand_swings_2f,
		             swing,
		             t1,
		             t5,
		             float (!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// entity g = VR_FireGrenadeMissile(cVR_MainHand);
		g_ = qc::VR_FireGrenadeMissile (qk::cVR_MainHand).ofs ();
		// vector kept = VR_PIT_Kept(g);
		kept = qc::VR_PIT_Kept (self, Ent (g_));
		// VR_Test_Check(vlen(kept) <= VR_PIT_SPREAD, sprintf("flat turn: grenade kept %.1f u/s", vlen(kept)));
		t0 = qbi::vlen (kept) <= qk::VR_PIT_SPREAD;
		F (OFS_RETURN) = qbi::vlen (kept);
		bi::sprintf (qstr::flat_turn_grenade_kept_1f_u, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// remove(g);
		bi::remove (Ent (g_));
		// p.velocity = vel0;
		p.set (&qfields::velocity, vel0);
		// cvar_set("vr_handsource_gate", "0");
		bi::cvar_set (qstr::vr_handsource_gate, qstr::n0);
		// VR_PIT_To(2, 4);
		qc::VR_PIT_To (2.0f, 4.0f);
		// };
		return;
	}
	// else if(vr_pit_s == 2)
	if (G->vr_pit_s == 2.0f)
	{
		// "motion tracked %g\n", swing, vlen(VRGetHandVel(cVR_MainHand)), VR_HandMotionTracked(p, cVR_MainHand)));
		t0 = qbi::vlen ((self->handvel * 1.0f) + (self->offhandvel * 0.0f));
		F (OFS_RETURN) = qc::VR_HandMotionTracked (p, qk::cVR_MainHand);
		qc::VR_Test_Print (
		    Str (QI (bi::sprintf (qstr::projinherit_flat_turn_vr_handsource_gate, swing, t0, F (OFS_RETURN)).bits ())));
		// VR_PIT_End();
		qc::VR_PIT_End ();
	}
	// };
}

// vr_projinherit_test.qc:264
void VR_ProjInheritTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ProjInheritTest_Frame);
	float ask;
	int p;
	glm::vec3 v4;
	// float ask = cvar_hget(cvarh_vr_projinherit_test);
	ask = qbi::cvar_hget (G->cvarh_vr_projinherit_test);
	// if(!ask)
	if (!QI (ask))
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// if(vr_pit_on != ask)
	if (G->vr_pit_on != ask)
	{
		// VR_Test_Begin("projinherit");
		qc::VR_Test_Begin (qstr::projinherit);
		// vr_pit_on = ask;
		G->vr_pit_on = ask;
		// vr_pit_rocket = cvar_hget(cvarh_vr_proj_inherit_rocket_across);
		G->vr_pit_rocket = qbi::cvar_hget (G->cvarh_vr_proj_inherit_rocket_across);
		// vr_pit_rel = VRGetHandPos(cVR_MainHand) - p.origin;
		v4 = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
		G->vr_pit_rel = v4 - E (p)->origin;
		// vr_pit_relt = time;
		G->vr_pit_relt = G->time;
		// VR_PIT_To(0, 2);
		qc::VR_PIT_To (0.0f, 2.0f);
	}
	// if(vr_pit_wait > 0)
	if (G->vr_pit_wait > 0.0f)
	{
		// vr_pit_wait = vr_pit_wait - 1;
		G->vr_pit_wait = G->vr_pit_wait - 1.0f;
		// return;
		return;
	}
	// if(time - vr_pit_t0 > VR_PIT_GIVEUP)
	if ((G->time - G->vr_pit_t0) > qk::VR_PIT_GIVEUP)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: test %g, state %g", ask, vr_pit_s));
		bi::sprintf (qstr::timed_out_test_g_state_g, ask, G->vr_pit_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// VR_PIT_End();
		qc::VR_PIT_End ();
		// return;
		return;
	}
	// entity oldSelf = self;
	// self = p; // (the hands' getters and the guns read self)
	const SelfScope selfScope {Ent (p)};
	// if(ask == 1) { VR_PIT_Mock(p); }
	if (ask == 1.0f)
	{
		qc::VR_PIT_Mock (Ent (p));
		// else if(ask == 2) { VR_PIT_Flat(p); }
	}
	else if (ask == 2.0f)
	{
		qc::VR_PIT_Flat (Ent (p));
		// else { VR_PIT_End(); }
	}
	else
	{
		qc::VR_PIT_End ();
		// self = oldSelf;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PIT_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_PIT_To (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_PIT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_PIT_End ();
	QCPP_DONEG ();
}
void VR_PIT_Arm ()
{
	float* const qg = qcvm->globals;
	qc::VR_PIT_Arm (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PIT_Nail ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_PIT_Nail ().ofs ();
}
void VR_PIT_Kept ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_PIT_Kept (game::self (), Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_PIT_LobbedWant ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_PIT_LobbedWant (game::self ());
	QSETV (OFS_RETURN, r);
}
void VR_PIT_Strafe ()
{
	float* const qg = qcvm->globals;
	qc::VR_PIT_Strafe (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PIT_Forward ()
{
	float* const qg = qcvm->globals;
	qc::VR_PIT_Forward (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PIT_Flick ()
{
	float* const qg = qcvm->globals;
	qc::VR_PIT_Flick (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PIT_Mock ()
{
	float* const qg = qcvm->globals;
	qc::VR_PIT_Mock (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PIT_Flat ()
{
	float* const qg = qcvm->globals;
	qc::VR_PIT_Flat (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_ProjInheritTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ProjInheritTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
