// vr_nail_test.cpp -- the game code of QuakeC's vr_nail_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/items.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_nail_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int model = 29;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_NLT_Next = 21663;
constexpr int VR_NLT_MarkSpikes = 21664;
constexpr int VR_NLT_NewSpike = 21665;
constexpr int VR_NLT_Fire = 21666;
constexpr int VR_NLT_CaseName = 21667;
constexpr int VR_NLT_NailTouch = 21668;
constexpr int VR_NLT_SweepLeft = 21669;
constexpr int VR_NLT_SweepNail = 21670;
constexpr int VR_NLT_Hang = 21671;
constexpr int VR_NLT_End = 21672;
constexpr int VR_NLT_BagShape = 21673;
constexpr int VR_NLT_BagReach = 21674;
constexpr int VR_NLT_InBag = 21675;
constexpr int VR_NLT_BagTouch = 21676;
constexpr int VR_NLT_BagNail = 21677;
constexpr int VR_NLT_BagLeft = 21678;
constexpr int VR_NLT_BagStep = 21679;
constexpr int VR_NLT_WoundStep = 21680;
constexpr int VR_NailTest_Frame = 21681;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_lava_nail {75425}; // "a lava nail"
constexpr game::StrImm a_lying_backpack_each_nail_met {75420}; // "a lying backpack: each nail met it at its drawn box (%g o..."
constexpr game::StrImm a_lying_backpack_no_nail_flew {75421}; // "a lying backpack: no nail flew on through it having pushe..."
constexpr game::StrImm a_lying_backpack_none_dropped {75414}; // "a lying backpack: none dropped"
constexpr game::StrImm a_lying_backpack_the_nails_across {75416}; // "a lying backpack: the nails across it met it from %g to %..."
constexpr game::StrImm a_lying_backpack_the_nails_over {75419}; // "a lying backpack: the nails over it met it up to %g over ..."
constexpr game::StrImm a_nail_s_hit_box_a {75411}; // "a nail's hit box: a point (mins %v, maxs %v)"
constexpr game::StrImm an_armed_grunt_s_nailgun {75409}; // "an armed grunt's nailgun"
constexpr game::StrImm lava_spike {55219}; // "lava_spike"
constexpr game::StrImm met {75417}; // "met"
constexpr game::StrImm missed {75418}; // "MISSED"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm nailtest {75435}; // "nailtest"
constexpr game::StrImm nailtest_debug_bag_nail_g_across {75412}; // "nailtest: debug bag nail %g across, %g up met %s at %v, t..."
constexpr game::StrImm nailtest_debug_sweep_g_met_s {75410}; // "nailtest: debug sweep %g met %s at %v\n"
constexpr game::StrImm nailtest_nails_hung_before_your_eyes {75434}; // "nailtest: nails hung before your eyes (vr_nail_scale %g)\n"
constexpr game::StrImm nailtest_no_lava_nails_here_dissolution {
    75422}; // "nailtest: no lava nails here (Dissolution of Eternity): t..."
constexpr game::StrImm nailtest_no_player_nl {75433}; // "nailtest: no player\n"
constexpr game::StrImm nailtest_the_backpack_lies_at_v {75415}; // "nailtest: the backpack lies at %v, angles %v; its drawn b..."
constexpr game::StrImm nailtest_the_nails_drawn_size_vr {75445}; // "nailtest: the nails' drawn size (vr_nail_scale %g; 1 befo..."
constexpr game::StrImm nailtest_vr_nail_speed_g_vr {75436}; // "nailtest: vr_nail_speed %g, vr_nailpistol_speed %g, vr_na..."
constexpr game::StrImm nailtest_wounds_s_s_owner_s {75426}; // "nailtest: wounds: %s (%s, owner %s): wound kind %g, blood..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm precise_hits_its_model_the_nails {75444}; // "precise hits (its model): the nails that met the grunt fr..."
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm progs_lspike_mdl {53426}; // "progs/lspike.mdl"
constexpr game::StrImm progs_s_spike_mdl {57018}; // "progs/s_spike.mdl"
constexpr game::StrImm progs_spike_mdl {57017}; // "progs/spike.mdl"
constexpr game::StrImm s_0f_u_s_flown_setting {75443}; // "%s: %.0f u/s flown (setting %g; before %g: x%.3f, want x1..."
constexpr game::StrImm s_no_nail {75438}; // "%s: no nail"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm the_armed_grunt {75427}; // "the armed grunt"
constexpr game::StrImm the_bag {75413}; // "the bag"
constexpr game::StrImm the_nail_test_s_next_case {75423}; // "the nail test's next case"
constexpr game::StrImm the_player {64279}; // "the player"
constexpr game::StrImm the_player_s_nail_pistol {75408}; // "the player's nail pistol"
constexpr game::StrImm the_player_s_nailgun {75406}; // "the player's nailgun"
constexpr game::StrImm the_player_s_super_nailgun {75407}; // "the player's super nailgun"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm timed_out_step_g {75437}; // "timed out (step %g)"
constexpr game::StrImm vr_debug_box3d_1_vr_physics {75446}; // "vr_debug_box3d 1; vr_physics_list spike; vr_debug_box3d %g\n"
constexpr game::StrImm vr_mock_hand_main_0_03 {75349}; // "vr_mock_hand main 0.03 1.69 -0.20 70 0 0\n"
constexpr game::StrImm vr_nail_test {52696}; // "vr_nail_test"
constexpr game::StrImm wounds_s_burns_wound_kind_g {75428}; // "wounds: %s burns (wound kind %g, want %g)"
constexpr game::StrImm wounds_s_dents_and_bleeds_wound {75430}; // "wounds: %s dents and bleeds (wound kind %g, want %g)"
constexpr game::StrImm wounds_s_no_nail {75424}; // "wounds: %s: no nail"
constexpr game::StrImm wounds_s_not_burnt_nail_s {75432}; // "wounds: %s not burnt (nail %s, on fire %g)"
constexpr game::StrImm wounds_s_spawned_blood_g {75431}; // "wounds: %s spawned blood (+%g)"
constexpr game::StrImm wounds_s_struck_a_wound_event {75429}; // "wounds: %s struck (a wound event)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_nail_test.qc:44
void VR_NLT_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_Next);
	// void() VR_NLT_Next = { vr_nlt_step++; vr_nlt_frames = 0; };
	G->vr_nlt_step = G->vr_nlt_step + 1.0f;
	G->vr_nlt_frames = 0.0f;
}

// vr_nail_test.qc:47
void VR_NLT_MarkSpikes ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_MarkSpikes);
	int e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	while (frame.turn () && e)
	{
		Ent (e).set (&qfields::vr_nlt_mark, 1.0f);
		e = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
	}
}

// vr_nail_test.qc:53
Ent VR_NLT_NewSpike ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_NewSpike);
	int e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	while (frame.turn () && e)
	{
		if (!QI (E (e)->vr_nlt_mark))
		{
			return Ent (e);
		}
		e = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
	}
	return G->world;
}

// vr_nail_test.qc:65
void VR_NLT_Fire (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_Fire);
	int p = G->vr_nlt_player.ofs ();
	int os = G->self.ofs ();
	qc::VR_NLT_MarkSpikes ();
	if (xCase == 3.0f)
	{
		int a = G->vr_nlt_g.ofs ();
		G->self = Ent (a);
		Ent (a).set (&qfields::enemy, Ent (p));
		if (E (a)->vr_ag_prop)
		{
			Ent (E (E (a)->vr_ag_prop)->weaponinst).set (&qfields::wi_clip, 50.0f);
			qc::VR_AG_ShootProp (E (a)->vr_ag_prop);
		}
	}
	else
	{
		G->self = Ent (p);
		float wid = xCase == 0.0f ? WID_NAILGUN : (xCase == 1.0f ? WID_SUPER_NAILGUN : WID_NAILPISTOL);
		qc::VR_WeaponUtil_EntAddWeapon (G->self, wid);
		float ternary_77506 = xCase == 2.0f ? qc::VR_NailPistol_MagSize () : 50.0f;
		qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, wid, 0.0f, ternary_77506);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		game::self ().set (&qfields::ammo_nails, qbi::max_ (E (G->self)->ammo_nails, 100.0f));
		if (xCase == 2.0f)
		{
			qc::W_FireNailPistol (qk::cVR_MainHand);
		}
		else
		{
			qc::W_FireSpikes (qk::cVR_MainHand, 0.0f);
		}
	}
	G->self = Ent (os);
	G->vr_nlt_nail = qc::VR_NLT_NewSpike ();
}

// vr_nail_test.qc:91
Str VR_NLT_CaseName (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_CaseName);
	if (xCase == 0.0f)
	{
		return qstr::the_player_s_nailgun;
	}
	if (xCase == 1.0f)
	{
		return qstr::the_player_s_super_nailgun;
	}
	if (xCase == 2.0f)
	{
		return qstr::the_player_s_nail_pistol;
	}
	return qstr::an_armed_grunt_s_nailgun;
}

// vr_nail_test.qc:99
void VR_NLT_NailTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_NailTouch);
	if (qbi::cvar_hget (G->cvarh_developer) > 1.0f)
	{
		bi::dprint (
		    bi::sprintf (qstr::nailtest_debug_sweep_g_met_s, self->vr_nlt_off, E (G->other)->classname.bits (), self->origin));
	}
	if (G->other == G->vr_nlt_g)
	{
		if (self->vr_nlt_off == 0.0f)
		{
			G->vr_nlt_hit0 = 1.0f;
		}
		G->vr_nlt_hitlo = qbi::min_ (G->vr_nlt_hitlo, self->vr_nlt_off);
		G->vr_nlt_hithi = qbi::max_ (G->vr_nlt_hithi, self->vr_nlt_off);
	}
	bi::remove (self);
}

// vr_nail_test.qc:114
float VR_NLT_SweepLeft ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_SweepLeft);
	float c = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->touch == game::Fn (fnum::VR_NLT_NailTouch))
		{
			c = c + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
	}
	return c;
}

// vr_nail_test.qc:124
void VR_NLT_SweepNail (float xOff)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_SweepNail);
	int n;
	int g_ = G->vr_nlt_g.ofs ();
	glm::vec3 dir = E (g_)->origin - E (G->vr_nlt_player)->origin;
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	glm::vec3 side = glm::vec3 (0.0f, 0.0f, 0.0f);
	side.x = 0.0f - dir.y;
	side.y = dir.x;
	{
		const SelfScope selfScope (G->vr_nlt_player);
		n = qc::launch_spike (((E (g_)->origin + glm::vec3 (0.0f, 0.0f, 8.0f)) - (dir * 200.0f)) + (side * xOff), dir).ofs ();
	}
	Ent (n).set (&qfields::touch, game::Fn (fnum::VR_NLT_NailTouch));
	Ent (n).set (&qfields::vr_nlt_off, xOff);
	if (xOff == 0.0f)
	{
		int t0 = QI (qveq (E (n)->mins, glm::vec3 (0.0f, 0.0f, 0.0f)) && qveq (E (n)->maxs, glm::vec3 (0.0f, 0.0f, 0.0f)));
		bi::sprintf (qstr::a_nail_s_hit_box_a, E (n)->mins, E (n)->maxs);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	}
}

// vr_nail_test.qc:147
Ent VR_NLT_Hang (Str xModel, glm::vec3 xAt, glm::vec3 xDir, float xLife)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_Hang);
	int n;
	{
		const SelfScope selfScope (G->vr_nlt_player);
		n = qc::launch_spike (xAt, xDir).ofs ();
	}
	bi::setmodel (Ent (n), xModel);
	bi::setsize (Ent (n), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	Ent (n).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (n).set (&qfields::solid, qk::SOLID_NOT);
	Ent (n).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (n).set (&qfields::touch, game::Fn (fnum::SUB_Null));
	Ent (n).set (&qfields::nextthink, G->time + xLife);
	return Ent (n);
}

// vr_nail_test.qc:163
void VR_NLT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_End);
	if (G->vr_nlt_g)
	{
		qc::VR_AGT_Remove (G->vr_nlt_g);
		G->vr_nlt_g = G->world;
	}
	if (G->vr_nlt_t)
	{
		qc::VR_AGT_Remove (G->vr_nlt_t);
		G->vr_nlt_t = G->world;
	}
	G->vr_nlt_player.set (&qfields::flags,
	                      E (G->vr_nlt_player)->flags - (float)((int)E (G->vr_nlt_player)->flags & (int)qk::FL_NOTARGET));
	qc::VR_Test_Verdict ();
	G->vr_nlt_step = 0.0f;
}

// vr_nail_test.qc:195
void VR_NLT_BagShape ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_BagShape);
	int b = G->vr_nlt_bag.ofs ();
	glm::vec3 a = E (b)->angles;
	// (an alias model's pitch, as held::axesFromAngles)
	a.x = 0.0f - a.x;
	bi::makevectors (a);
	G->vr_nlt_bx = G->v_forward;
	G->vr_nlt_by = glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right;
	G->vr_nlt_bz = G->v_up;
	glm::vec3 lo = bi::drawnbounds (Ent (b), 0.0f);
	glm::vec3 hi = bi::drawnbounds (Ent (b), 1.0f);
	glm::vec3 mid = (lo + hi) * 0.5f;
	G->vr_nlt_bhalf = (hi - lo) * 0.5f;
	G->vr_nlt_bhalf.x = qbi::max_ (G->vr_nlt_bhalf.x, 0.5f);
	G->vr_nlt_bhalf.y = qbi::max_ (G->vr_nlt_bhalf.y, 0.5f);
	G->vr_nlt_bhalf.z = qbi::max_ (G->vr_nlt_bhalf.z, 0.5f);
	glm::vec3 v0 = E (b)->origin + (G->vr_nlt_bx * mid.x);
	v0 = v0 + (G->vr_nlt_by * mid.y);
	G->vr_nlt_bmid = v0 + (G->vr_nlt_bz * mid.z);
}

// vr_nail_test.qc:215
float VR_NLT_BagReach (glm::vec3 s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_BagReach);
	float t0 = G->vr_nlt_bhalf.x * qbi::fabs (qdot (G->vr_nlt_bx, s));
	return (t0 + (G->vr_nlt_bhalf.y * qbi::fabs (qdot (G->vr_nlt_by, s)))) +
	       (G->vr_nlt_bhalf.z * qbi::fabs (qdot (G->vr_nlt_bz, s)));
}

// vr_nail_test.qc:221
float VR_NLT_InBag (glm::vec3 p, float xGrow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_InBag);
	glm::vec3 d = p - G->vr_nlt_bmid;
	return (qbi::fabs (qdot (d, G->vr_nlt_bx)) <= (G->vr_nlt_bhalf.x + xGrow)) &&
	       (qbi::fabs (qdot (d, G->vr_nlt_by)) <= (G->vr_nlt_bhalf.y + xGrow)) &&
	       (qbi::fabs (qdot (d, G->vr_nlt_bz)) <= (G->vr_nlt_bhalf.z + xGrow));
}

// vr_nail_test.qc:228
void VR_NLT_BagTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_BagTouch);
	int ternary;
	if (qbi::cvar_hget (G->cvarh_developer) > 1.0f)
	{
		if (G->other == G->vr_nlt_bag)
		{
			ternary = qstr::the_bag.id ();
		}
		else
		{
			ternary = E (G->other)->classname.id ();
		}
		bi::dprint (bi::sprintf (qstr::nailtest_debug_bag_nail_g_across,
		                         self->vr_nlt_off,
		                         self->vr_nlt_up,
		                         ternary,
		                         self->origin,
		                         E (G->vr_nlt_bag)->origin));
	}
	if (qc::VR_OwnerSpared (self, G->other) != 0.0f)
	{
		// (the player's body overlapping it, as spike_touch: a bag lying near him put the nails' start in him)
		return;
	}
	if (G->other == G->vr_nlt_bag)
	{
		G->vr_nlt_baghits = G->vr_nlt_baghits + 1.0f;
		if (self->vr_nlt_wide != 0.0f)
		{
			G->vr_nlt_bagwide = G->vr_nlt_bagwide + 1.0f;
		}
		if (!QI (qc::VR_NLT_InBag (self->origin, 1.5f)))
		{
			G->vr_nlt_bagoff = G->vr_nlt_bagoff + 1.0f;
		}
		if ((self->vr_nlt_off == 0.0f) && (self->vr_nlt_up == 0.0f))
		{
			G->vr_nlt_hit0 = 1.0f;
		}
		if (G->vr_nlt_axis == 0.0f)
		{
			G->vr_nlt_hitlo = qbi::min_ (G->vr_nlt_hitlo, self->vr_nlt_off);
			G->vr_nlt_hithi = qbi::max_ (G->vr_nlt_hithi, self->vr_nlt_off);
		}
		else
		{
			G->vr_nlt_uphi = qbi::max_ (G->vr_nlt_uphi, self->vr_nlt_up);
		}
	}
	else
	{
		if (qbi::vlen (E (G->vr_nlt_bag)->origin - G->vr_nlt_bat) > 0.100000001f)
		{
			// (it went on, and the bag moved: its shape was met, not its box)
			G->vr_nlt_bagthru = G->vr_nlt_bagthru + 1.0f;
			G->vr_nlt_bat = E (G->vr_nlt_bag)->origin;
		}
	}
	bi::remove (self);
}

// vr_nail_test.qc:265
void VR_NLT_BagNail (float xOff, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_BagNail);
	int n;
	glm::vec3 d = G->vr_nlt_bmid - E (G->vr_nlt_player)->origin;
	d.z = 0.0f;
	float back = qbi::min_ (100.0f, qbi::vlen (d));
	{
		const SelfScope selfScope (G->vr_nlt_player);
		glm::vec3 v0 = (G->vr_nlt_bmid + (glm::vec3 (0.0f, 0.0f, 1.0f) * xUp)) - (G->vr_nlt_dir * back);
		n = qc::launch_spike (v0 + (G->vr_nlt_side * xOff), G->vr_nlt_dir).ofs ();
	}
	Ent (n).set (&qfields::touch, game::Fn (fnum::VR_NLT_BagTouch));
	Ent (n).set (&qfields::vr_nlt_off, xOff);
	Ent (n).set (&qfields::vr_nlt_up, xUp);
	Ent (n).set (&qfields::vr_nlt_wide,
	             float ((qbi::fabs (xOff) > (G->vr_nlt_reach + 1.0f)) || (xUp > (G->vr_nlt_reachup + 1.0f))));
	// (the step's safety net is per nail: past the bag one flies on to a far wall, 44 of them over 16 s)
	G->vr_nlt_frames = 2.0f;
}

// vr_nail_test.qc:281
float VR_NLT_BagLeft ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_BagLeft);
	float c = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->touch == game::Fn (fnum::VR_NLT_BagTouch))
		{
			c = c + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
	}
	return c;
}

// vr_nail_test.qc:289
void VR_NLT_BagStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_BagStep);
	if (G->vr_nlt_frames == 1.0f)
	{
		// (The weapons this test's own grunts dropped lie in the nails' way: a nail pushed one, it slid into the bag and
		// turned it, and the next nail that passed the bag was counted as having pushed it. The map's own lie far off.)
		for (Ent w = bi::find (G->world, fld::classname, qstr::thrown_weapon); w;)
		{
			const Ent next = bi::find (w, fld::classname, qstr::thrown_weapon);
			if (qbi::vlen (w->origin - E (G->vr_nlt_player)->origin) < 400.0f)
				bi::remove (w);
			w = next;
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->vr_nlt_player)->angles.y);
		bi::traceline (E (G->vr_nlt_player)->origin, E (G->vr_nlt_player)->origin + (G->v_forward * 160.0f), 1.0f, G->vr_nlt_player);
		int os = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		bi::setorigin (G->self, (G->trace_endpos - (G->v_forward * 24.0f)) + glm::vec3 (0.0f, 0.0f, 24.0f));
		game::self ().set (&qfields::flags, qk::FL_MONSTER);
		game::self ().set (&qfields::ammo_shells, 5.0f);
		qc::DropBackpack (game::self ());
		bi::remove (G->self);
		G->self = Ent (os);
		G->vr_nlt_bag = G->world;
		int nb = bi::find (G->world, fld::model, qstr::progs_backpack_mdl).ofs ();
		while (frame.turn () && nb)
		{
			G->vr_nlt_bag = Ent (nb);
			nb = bi::find (Ent (nb), fld::model, qstr::progs_backpack_mdl).ofs ();
		}
		G->vr_nlt_settled = 0.0f;
		if (!G->vr_nlt_bag)
		{
			qc::VR_Test_Check (0.0f, qstr::a_lying_backpack_none_dropped);
			qc::VR_NLT_End ();
		}
		return;
	}
	int b = G->vr_nlt_bag.ofs ();
	if (G->vr_nlt_settled < 30.0f)
	{
		if ((float)((int)E (b)->flags & (int)qk::FL_ONGROUND) && (qbi::vlen (E (b)->velocity) < 1.0f))
		{
			G->vr_nlt_settled = G->vr_nlt_settled + 1.0f;
		}
		else
		{
			G->vr_nlt_settled = 0.0f;
		}
		if (G->vr_nlt_settled == 30.0f)
		{
			qc::VR_NLT_BagShape ();
			G->vr_nlt_dir = G->vr_nlt_bmid - E (G->vr_nlt_player)->origin;
			G->vr_nlt_dir.z = 0.0f;
			G->vr_nlt_dir = qbi::normalize (G->vr_nlt_dir);
			G->vr_nlt_side = glm::vec3 (0.0f, 0.0f, 0.0f);
			G->vr_nlt_side.x = 0.0f - G->vr_nlt_dir.y;
			G->vr_nlt_side.y = G->vr_nlt_dir.x;
			G->vr_nlt_reach = qc::VR_NLT_BagReach (G->vr_nlt_side);
			G->vr_nlt_reachup = qc::VR_NLT_BagReach (glm::vec3 (0.0f, 0.0f, 1.0f));
			G->vr_nlt_bat = E (b)->origin;
			G->vr_nlt_axis = 0.0f;
			G->vr_nlt_k = -30.0f;
			G->vr_nlt_hitlo = 1000.0f;
			G->vr_nlt_hithi = -1000.0f;
			G->vr_nlt_uphi = -1000.0f;
			G->vr_nlt_hit0 = 0.0f;
			G->vr_nlt_bagthru = 0.0f;
			G->vr_nlt_bagoff = 0.0f;
			G->vr_nlt_bagwide = 0.0f;
			G->vr_nlt_baghits = 0.0f;
			bi::dprint (
			    bi::sprintf (qstr::nailtest_the_backpack_lies_at_v, E (b)->origin, E (b)->angles, G->vr_nlt_bmid, G->vr_nlt_bhalf));
		}
		return;
	}
	if (qc::VR_NLT_BagLeft () != 0.0f)
	{
		// (its nail still flying)
		return;
	}
	if ((G->vr_nlt_axis == 0.0f) && (G->vr_nlt_k <= 30.0f))
	{
		qc::VR_NLT_BagNail (G->vr_nlt_k, 0.0f);
		G->vr_nlt_k = G->vr_nlt_k + 2.0f;
		return;
	}
	if (G->vr_nlt_axis == 0.0f)
	{
		G->vr_nlt_axis = 1.0f;
		G->vr_nlt_k = 0.0f;
	}
	if (G->vr_nlt_k <= 24.0f)
	{
		qc::VR_NLT_BagNail (0.0f, G->vr_nlt_k);
		G->vr_nlt_k = G->vr_nlt_k + 2.0f;
		return;
	}
	float t0 = (G->vr_nlt_hit0 && (G->vr_nlt_bagwide == 0.0f) && (G->vr_nlt_hitlo >= ((0.0f - G->vr_nlt_reach) - 1.0f))) &&
	           G->vr_nlt_hithi <= (G->vr_nlt_reach + 1.0f);
	bi::sprintf (qstr::a_lying_backpack_the_nails_across,
	             G->vr_nlt_hitlo,
	             G->vr_nlt_hithi,
	             G->vr_nlt_hit0 != 0.0f ? qstr::met.id () : qstr::missed.id (),
	             G->vr_nlt_reach,
	             G->vr_nlt_bagwide);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_nlt_uphi >= 0.0f && G->vr_nlt_uphi <= (G->vr_nlt_reachup + 1.0f);
	bi::sprintf (qstr::a_lying_backpack_the_nails_over, G->vr_nlt_uphi, G->vr_nlt_reachup);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (G->vr_nlt_baghits > 0.0f) && float (G->vr_nlt_bagoff == 0.0f);
	bi::sprintf (qstr::a_lying_backpack_each_nail_met, G->vr_nlt_bagoff, G->vr_nlt_baghits);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_nlt_bagthru == 0.0f && qbi::vlen (E (b)->origin - G->vr_nlt_bat) <= 0.100000001f;
	bi::sprintf (qstr::a_lying_backpack_no_nail_flew, G->vr_nlt_bagthru);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (b));
	G->vr_nlt_bag = G->world;
	qc::VR_NLT_End ();
}

// vr_nail_test.qc:386
void VR_NLT_WoundStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_WoundStep);
	float t0;
	float c = G->vr_nlt_case;
	int t = G->vr_nlt_t.ofs ();
	if (G->vr_nlt_frames == 2.0f)
	{
		if ((c == 4.0f) && (!G->vr_have_lava))
		{
			bi::dprint (qstr::nailtest_no_lava_nails_here_dissolution);
			qc::VR_NLT_End ();
			return;
		}
		// (it lives through every nail)
		Ent (t).set (&qfields::health, 1000.0f);
		if (E (t)->burn_fire)
		{
			qc::VR_Burn_Out (E (t)->burn_fire, qstr::the_nail_test_s_next_case);
		}
		G->vr_nlt_wsent = G->vr_wound_sent;
		G->vr_nlt_bsent = G->vr_blood_sent;
		G->vr_wound_lastkind = 0.0f;
		qc::VR_NLT_Fire (c == 4.0f ? 0.0f : c);
		int n = G->vr_nlt_nail.ofs ();
		if (!n)
		{
			bi::sprintf (qstr::wounds_s_no_nail, c == 4.0f ? qstr::a_lava_nail.id () : qc::VR_NLT_CaseName (c).id ());
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			G->vr_nlt_frames = 100.0f;
			return;
		}
		glm::vec3 chest = ((E (t)->absmin + E (t)->absmax) * 0.5f) + glm::vec3 (0.0f, 0.0f, 6.0f);
		glm::vec3 d = chest - E (G->vr_nlt_player)->origin;
		d.z = 0.0f;
		d = qbi::normalize (d);
		bi::setorigin (Ent (n), chest - (d * 48.0f));
		Ent (n).set (&qfields::velocity, d * qbi::vlen (E (n)->velocity));
		Ent (n).set (&qfields::angles, bi::vectoangles (E (n)->velocity));
		if (c == 4.0f)
		{
			qc::VR_Burn_NailToLava (Ent (n), E (n)->origin, Ent (n));
		}
		G->vr_nlt_nclass = E (n)->classname;
		return;
	}
	if (G->vr_nlt_frames < 3.0f)
	{
		return;
	}
	// (still flying: freed, it has none)
	if (QCPP_SEQ (E (G->vr_nlt_nail)->classname, qstr::spike) || QCPP_SEQ (E (G->vr_nlt_nail)->classname, qstr::lava_spike))
	{
		G->vr_nlt_nclass = E (G->vr_nlt_nail)->classname;
	}
	if ((G->vr_wound_sent == G->vr_nlt_wsent) && (G->vr_nlt_frames < 60.0f))
	{
		// (in flight)
		return;
	}
	int nm = c == 4.0f ? qstr::a_lava_nail.id () : qc::VR_NLT_CaseName (c).id ();
	float k = G->vr_wound_lastkind;
	float blood = G->vr_blood_sent - G->vr_nlt_bsent;
	if (G->vr_nlt_frames < 100.0f)
	{
		bi::dprint (bi::sprintf (qstr::nailtest_wounds_s_s_owner_s,
		                         nm,
		                         G->vr_nlt_nclass,
		                         c == 3.0f ? qstr::the_armed_grunt.id () : qstr::the_player.id (),
		                         k,
		                         blood,
		                         float (E (t)->burn_fire != G->world),
		                         E (t)->health));
		if (c == 4.0f)
		{
			t0 = k == qk::QVR_WOUND_BURN;
			bi::sprintf (qstr::wounds_s_burns_wound_kind_g, nm, k, qk::QVR_WOUND_BURN);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = G->vr_wound_sent > G->vr_nlt_wsent;
			bi::sprintf (qstr::wounds_s_struck_a_wound_event, nm);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = k == qk::QVR_WOUND_NAIL;
			bi::sprintf (qstr::wounds_s_dents_and_bleeds_wound, nm, k, qk::QVR_WOUND_NAIL);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = blood > 0.0f;
			bi::sprintf (qstr::wounds_s_spawned_blood_g, nm, blood);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = QCPP_SEQ (G->vr_nlt_nclass, qstr::spike) && E (t)->burn_fire == G->world;
			bi::sprintf (qstr::wounds_s_not_burnt_nail_s, nm, G->vr_nlt_nclass, float (E (t)->burn_fire != G->world));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
	}
	G->vr_nlt_nail = G->world;
	G->vr_nlt_case = G->vr_nlt_case + 1.0f;
	G->vr_nlt_frames = 0.0f;
	if (G->vr_nlt_case > 4.0f)
	{
		qc::VR_NLT_End ();
	}
}

// vr_nail_test.qc:466
void VR_NailTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailTest_Frame);
	float t0;
	float req = qbi::cvar_hget (G->cvarh_vr_nail_test);
	if (req != 0.0f)
	{
		bi::cvar_set (qstr::vr_nail_test, qstr::n0);
		G->vr_nlt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		if (!G->vr_nlt_player)
		{
			bi::dprint (qstr::nailtest_no_player_nl);
			return;
		}
		if (req == 2.0f)
		{
			bi::makevectors (E (G->vr_nlt_player)->v_angle);
			glm::vec3 eye = (E (G->vr_nlt_player)->origin + E (G->vr_nlt_player)->view_ofs) + (G->v_forward * 40.0f);
			qc::VR_NLT_Hang (qstr::progs_spike_mdl, eye - (G->v_right * 8.0f), G->v_right, 30.0f);
			qc::VR_NLT_Hang (qstr::progs_s_spike_mdl, eye, G->v_right, 30.0f);
			if (G->vr_have_lava != 0.0f)
			{
				qc::VR_NLT_Hang (qstr::progs_lspike_mdl, eye + (G->v_right * 8.0f), G->v_right, 30.0f);
			}
			bi::dprint (bi::sprintf (qstr::nailtest_nails_hung_before_your_eyes, qbi::cvar_hget (G->cvarh_vr_nail_scale)));
			return;
		}
		qc::VR_Test_Begin (qstr::nailtest);
		if (req == 3.0f)
		{
			G->vr_nlt_step = 4.0f;
			G->vr_nlt_frames = 0.0f;
			return;
		}
		if (req == 4.0f)
		{
			G->vr_nlt_player.set (&qfields::flags, (float)((int)E (G->vr_nlt_player)->flags | (int)qk::FL_NOTARGET));
			G->vr_npt_player = G->vr_nlt_player;
			// (the armed grunt whose nail is the enemy's)
			G->vr_nlt_g = qc::VR_NPT_Grunt (400.0f, WID_NAILGUN, 0.0f);
			// (the one they strike)
			G->vr_nlt_t = qc::VR_NPT_Grunt (200.0f, -1.0f, 0.0f);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->vr_nlt_player)->angles.y);
			// (aside: the other one in its way would hold its fire)
			bi::setorigin (G->vr_nlt_g, E (G->vr_nlt_g)->origin + (G->v_right * 96.0f));
			G->vr_nlt_case = 0.0f;
			G->vr_nlt_step = 10.0f;
			G->vr_nlt_frames = -10.0f;
			return;
		}
		G->vr_nlt_player.set (&qfields::flags, (float)((int)E (G->vr_nlt_player)->flags | (int)qk::FL_NOTARGET));
		// (VR_NPT_Grunt's: vr_nailpistol_test.qc)
		G->vr_npt_player = G->vr_nlt_player;
		G->vr_nlt_g = qc::VR_NPT_Grunt (400.0f, WID_NAILGUN, 0.0f);
		G->vr_nlt_case = 0.0f;
		G->vr_nlt_step = 1.0f;
		// (the main hand's pose settled first)
		G->vr_nlt_frames = -10.0f;
		// (level, at the eye: the nail pistol's aim test's sight picture)
		bi::localcmd (qstr::vr_mock_hand_main_0_03);
		t0 = qbi::cvar_hget (G->cvarh_vr_nail_speed);
		int t1 = QI (qbi::cvar_hget (G->cvarh_vr_nailpistol_speed));
		bi::dprint (bi::sprintf (qstr::nailtest_vr_nail_speed_g_vr, t0, t1, qbi::cvar_hget (G->cvarh_vr_nail_scale)));
		return;
	}
	if (!QI (G->vr_nlt_step))
	{
		return;
	}
	G->vr_nlt_frames = G->vr_nlt_frames + 1.0f;
	float s = G->vr_nlt_step;
	if (G->vr_nlt_frames > 1200.0f)
	{
		bi::sprintf (qstr::timed_out_step_g, s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_NLT_End ();
		return;
	}
	if (s == 1.0f)
	{
		if (G->vr_nlt_frames == 2.0f)
		{
			qc::VR_NLT_Fire (G->vr_nlt_case);
			if (!G->vr_nlt_nail)
			{
				I (OFS_RETURN) = qc::VR_NLT_CaseName (G->vr_nlt_case).id ();
				bi::sprintf (qstr::s_no_nail, F (OFS_RETURN));
				qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
				G->vr_nlt_frames = 6.0f;
			}
		}
		else if ((G->vr_nlt_frames == 3.0f) && G->vr_nlt_nail.bits ())
		{
			G->vr_nlt_o1 = E (G->vr_nlt_nail)->origin;
			G->vr_nlt_t1 = G->time;
		}
		else if ((G->vr_nlt_frames == 5.0f) && G->vr_nlt_nail.bits ())
		{
			F (OFS_RETURN) = qbi::vlen (E (G->vr_nlt_nail)->origin - G->vr_nlt_o1);
			F (OFS_PARM0) = 0.00100000005f;
			F (OFS_PARM1) = G->time - G->vr_nlt_t1;
			t0 = F (OFS_RETURN);
			QCPP_BUILTIN (774952, 2, 58); // max
			float flown = t0 / F (OFS_RETURN);
			float want = G->vr_nlt_case == 2.0f ? qbi::cvar_hget (G->cvarh_vr_nailpistol_speed)
			                                    : qbi::cvar_hget (G->cvarh_vr_nail_speed);
			// Reference flight speeds before the 35% increase.
			float before = G->vr_nlt_case == 2.0f ? 3530.0f : 2375.0f;
			float r = flown / before;
			// VR_Test_Check(fabs(flown - want) <= want * 0.01 && r >= 1.34 && r <= 1.36,
			t0 = (qbi::fabs (flown - want) <= (want * 0.00999999978f)) && (r >= 1.34f) && (r <= 1.36f);
			// sprintf("%s: %.0f u/s flown (setting %g; before %g: x%.3f, want x1.34..1.36)", VR_NLT_CaseName(vr_nlt_case),
			I (OFS_RETURN) = qc::VR_NLT_CaseName (G->vr_nlt_case).id ();
			bi::sprintf (qstr::s_0f_u_s_flown_setting, F (OFS_RETURN), flown, want, before, r);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::remove (G->vr_nlt_nail);
			G->vr_nlt_nail = G->world;
		}
		if (!(G->vr_nlt_frames >= 6.0f))
		{
			return;
		}
		G->vr_nlt_case = G->vr_nlt_case + 1.0f;
		G->vr_nlt_frames = 0.0f;
		if (!(G->vr_nlt_case > 3.0f))
		{
			return;
		}
		qc::VR_AGT_Remove (G->vr_nlt_g);
		G->vr_nlt_g = qc::VR_NPT_Grunt (256.0f, -1.0f, 0.0f);
		qc::VR_NLT_Next ();
		return;
	}
	if (s == 2.0f)
	{
		if (G->vr_nlt_frames == 1.0f)
		{
			G->vr_nlt_hitlo = 1000.0f;
			G->vr_nlt_hithi = -1000.0f;
			G->vr_nlt_hit0 = 0.0f;
			G->vr_nlt_k = -30.0f;
			return;
		}
		if (qc::VR_NLT_SweepLeft () != 0.0f)
		{
			return;
		}
		if (G->vr_nlt_k <= 30.0f)
		{
			qc::VR_NLT_SweepNail (G->vr_nlt_k);
			G->vr_nlt_k = G->vr_nlt_k + 2.0f;
			return;
		}
		float lim = 16.0f + qbi::cvar_hget (G->cvarh_vr_hit_tolerance_guns);
		t0 = (G->vr_nlt_hit0 != 0.0f) && (G->vr_nlt_hitlo >= (0.0f - lim));
		t0 = (G->vr_nlt_hit0 && t0) && (G->vr_nlt_hithi <= lim);
		bi::sprintf (qstr::precise_hits_its_model_the_nails,
		             G->vr_nlt_hitlo,
		             G->vr_nlt_hithi,
		             G->vr_nlt_hit0 != 0.0f ? qstr::met.id () : qstr::missed.id (),
		             lim);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_nlt_frames = 0.0f;
		qc::VR_AGT_Remove (G->vr_nlt_g);
		G->vr_nlt_g = G->world;
		qc::VR_NLT_Next ();
		return;
	}
	if (s == 3.0f)
	{
		if (G->vr_nlt_frames == 1.0f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->vr_nlt_player)->angles.y);
			glm::vec3 at = (E (G->vr_nlt_player)->origin + (G->v_forward * 64.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
			qc::VR_NLT_Hang (qstr::progs_spike_mdl, at - (G->v_right * 8.0f), G->v_right, 2.0f);
			qc::VR_NLT_Hang (qstr::progs_s_spike_mdl, at + (G->v_right * 8.0f), G->v_right, 2.0f);
			return;
		}
		if (G->vr_nlt_frames == 4.0f)
		{
			bi::dprint (bi::sprintf (qstr::nailtest_the_nails_drawn_size_vr, qbi::cvar_hget (G->cvarh_vr_nail_scale)));
			bi::localcmd (bi::sprintf (qstr::vr_debug_box3d_1_vr_physics, qbi::cvar_hget (G->cvarh_vr_debug_box3d)));
			return;
		}
		if (!(G->vr_nlt_frames == 7.0f))
		{
			return;
		}
		int e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
		while (frame.turn () && e)
		{
			int nx = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
			if (E (e)->movetype == qk::MOVETYPE_NONE)
			{
				bi::remove (Ent (e));
			}
			e = nx;
		}
		qc::VR_NLT_Next ();
		return;
	}
	if (s == 4.0f)
	{
		qc::VR_NLT_BagStep ();
		return;
	}
	if (s == 10.0f)
	{
		qc::VR_NLT_WoundStep ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
