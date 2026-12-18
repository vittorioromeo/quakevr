// vr_nail_test.cpp -- the game code of QuakeC's vr_nail_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/items.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_nail_test.h"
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
constexpr int model = 29;
} // namespace fld
namespace qb
{
} // namespace qb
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
	int e;
	// entity e = find(world, classname, "spike");
	e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	// while(e) { e.vr_nlt_mark = TRUE; e = find(e, classname, "spike"); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		Ent (e).set (&qfields::vr_nlt_mark, G->TRUE_);
		e = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
	}
	// };
}

// vr_nail_test.qc:53
Ent VR_NLT_NewSpike ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_NewSpike);
	int e;
	// entity e = find(world, classname, "spike");
	e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(!e.vr_nlt_mark) { return e; }
		if (!QI (E (e)->vr_nlt_mark))
		{
			return Ent (e);
		}
		// e = find(e, classname, "spike");
		e = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
	}
	// }
	// return world;
	return G->world;
}

// vr_nail_test.qc:65
void VR_NLT_Fire (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_Fire);
	float wid, ternary, ternary_77505, ternary_77506, t0;
	int p, os, a;
	// entity p = vr_nlt_player;
	p = G->vr_nlt_player.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// VR_NLT_MarkSpikes();
	qc::VR_NLT_MarkSpikes ();
	// if(xCase == 3)
	if (xCase == 3.0f)
	{
		// entity a = vr_nlt_g;
		a = G->vr_nlt_g.ofs ();
		// self = a;
		G->self = Ent (a);
		// a.enemy = p;
		Ent (a).set (&qfields::enemy, Ent (p));
		// if(a.vr_ag_prop) { a.vr_ag_prop.weaponinst.wi_clip = 50; VR_AG_ShootProp(a.vr_ag_prop); }
		if (E (a)->vr_ag_prop)
		{
			Ent (E (E (a)->vr_ag_prop)->weaponinst).set (&qfields::wi_clip, 50.0f);
			qc::VR_AG_ShootProp (E (a)->vr_ag_prop);
		}
		// else
		// self = p;
	}
	else
	{
		G->self = Ent (p);
		// float wid = xCase == 0 ? WID_NAILGUN : xCase == 1 ? WID_SUPER_NAILGUN : WID_NAILPISTOL;
		if (xCase == 0.0f)
		{
			ternary = 6.0f;
		}
		else
		{
			if (xCase == 1.0f)
			{
				ternary_77505 = 7.0f;
			}
			else
			{
				ternary_77505 = 29.0f;
			}
			ternary = ternary_77505;
		}
		wid = ternary;
		// VR_WeaponUtil_EntAddWeapon(self, wid);
		qc::VR_WeaponUtil_EntAddWeapon (G->self, wid);
		// VRGiveEntWeapon(self, cVR_MainHand, wid, 0, xCase == 2 ? VR_NailPistol_MagSize() : 50);
		if (xCase == 2.0f)
		{
			t0 = qc::VR_NailPistol_MagSize ();
			ternary_77506 = t0;
		}
		else
		{
			ternary_77506 = 50.0f;
		}
		qc::VRGiveEntWeapon (G->self, G->TRUE_, wid, 0.0f, ternary_77506);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// self.ammo_nails = max(self.ammo_nails, 100);
		game::self ().set (&qfields::ammo_nails, qbi::max_ (E (G->self)->ammo_nails, 100.0f));
		// if(xCase == 2) { W_FireNailPistol(cVR_MainHand); } else { W_FireSpikes(cVR_MainHand, 0); }
		if (xCase == 2.0f)
		{
			qc::W_FireNailPistol (G->TRUE_);
		}
		else
		{
			qc::W_FireSpikes (G->TRUE_, 0.0f);
			// self = os;
		}
	}
	G->self = Ent (os);
	// vr_nlt_nail = VR_NLT_NewSpike();
	G->vr_nlt_nail = qc::VR_NLT_NewSpike ();
	// };
}

// vr_nail_test.qc:91
Str VR_NLT_CaseName (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_CaseName);
	// if(xCase == 0) return "the player's nailgun";
	if (xCase == 0.0f)
	{
		return qstr::the_player_s_nailgun;
	}
	// if(xCase == 1) return "the player's super nailgun";
	if (xCase == 1.0f)
	{
		return qstr::the_player_s_super_nailgun;
	}
	// if(xCase == 2) return "the player's nail pistol";
	if (xCase == 2.0f)
	{
		return qstr::the_player_s_nail_pistol;
	}
	// return "an armed grunt's nailgun";
	return qstr::an_armed_grunt_s_nailgun;
}

// vr_nail_test.qc:99
void VR_NLT_NailTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_NailTouch);
	float t0;
	// if(cvar_hget(cvarh_developer) > 1)
	t0 = qbi::cvar_hget (G->cvarh_developer) > 1.0f;
	if (QI (t0))
	{
		// dprint(sprintf("nailtest: debug sweep %g met %s at %v\n", self.vr_nlt_off, other.classname, self.origin));
		bi::dprint (
		    bi::sprintf (qstr::nailtest_debug_sweep_g_met_s, self->vr_nlt_off, E (G->other)->classname.bits (), self->origin));
	}
	// if(other == vr_nlt_g)
	if (G->other == G->vr_nlt_g)
	{
		// if(self.vr_nlt_off == 0) { vr_nlt_hit0 = TRUE; }
		if (self->vr_nlt_off == 0.0f)
		{
			G->vr_nlt_hit0 = G->TRUE_;
		}
		// vr_nlt_hitlo = min(vr_nlt_hitlo, self.vr_nlt_off);
		G->vr_nlt_hitlo = qbi::min_ (G->vr_nlt_hitlo, self->vr_nlt_off);
		// vr_nlt_hithi = max(vr_nlt_hithi, self.vr_nlt_off);
		G->vr_nlt_hithi = qbi::max_ (G->vr_nlt_hithi, self->vr_nlt_off);
	}
	// remove(self);
	bi::remove (self);
	// };
}

// vr_nail_test.qc:114
float VR_NLT_SweepLeft ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_SweepLeft);
	float c;
	int e;
	// float c = 0;
	c = 0.0f;
	// entity e = find(world, classname, "spike");
	e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	// while(e) { if(e.touch == VR_NLT_NailTouch) { c++; } e = find(e, classname, "spike"); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		if (E (e)->touch == G->VR_NLT_NailTouch)
		{
			c = c + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
	}
	// return c;
	return c;
}

// vr_nail_test.qc:124
void VR_NLT_SweepNail (float xOff)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_SweepNail);
	float t6 = F (87828); // (read before written on a path: the VM's slot)
	int g_, n, t0;
	glm::vec3 dir, side, v0;
	// entity g = vr_nlt_g;
	g_ = G->vr_nlt_g.ofs ();
	// vector dir = g.origin - vr_nlt_player.origin;
	dir = E (g_)->origin - E (G->vr_nlt_player)->origin;
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// vector side = '0 0 0';
	side = glm::vec3 (0.0f, 0.0f, 0.0f);
	// side_x = -dir_y;
	side.x = 0.0f - dir.y;
	// side_y = dir_x;
	side.y = dir.x;
	// entity os = self;
	// self = vr_nlt_player;
	{
		const SelfScope selfScope (G->vr_nlt_player);
		// entity n = launch_spike(g.origin + '0 0 8' - dir * 200 + side * xOff, dir);
		v0 = (E (g_)->origin + glm::vec3 (0.0f, 0.0f, 8.0f)) - (dir * 200.0f);
		n = qc::launch_spike (v0 + (side * xOff), dir).ofs ();
		// self = os;
	}
	// n.touch = VR_NLT_NailTouch;
	Ent (n).set (&qfields::touch, G->VR_NLT_NailTouch);
	// n.vr_nlt_off = xOff;
	Ent (n).set (&qfields::vr_nlt_off, xOff);
	// if(xOff == 0)
	if (xOff == 0.0f)
	{
		// VR_Test_Check(n.mins == '0 0 0' && n.maxs == '0 0 0', sprintf("a nail's hit box: a point (mins %v, maxs %v)",
		t0 = QI (qveq (E (n)->mins, glm::vec3 (0.0f, 0.0f, 0.0f)));
		if (t0)
		{
			t6 = qveq (E (n)->maxs, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		t0 = QI (QF (t0) && t6);
		// n.mins, n.maxs));
		bi::sprintf (qstr::a_nail_s_hit_box_a, E (n)->mins, E (n)->maxs);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	}
	// };
}

// vr_nail_test.qc:147
Ent VR_NLT_Hang (Str xModel, glm::vec3 xAt, glm::vec3 xDir, float xLife)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_Hang);
	int n;
	// entity os = self;
	// self = vr_nlt_player;
	{
		const SelfScope selfScope (G->vr_nlt_player);
		// entity n = launch_spike(xAt, xDir);
		n = qc::launch_spike (xAt, xDir).ofs ();
		// self = os;
	}
	// setmodel(n, xModel);
	bi::setmodel (Ent (n), xModel);
	// setsize(n, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (n), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// n.movetype = MOVETYPE_NONE;
	Ent (n).set (&qfields::movetype, 0.0f);
	// n.solid = SOLID_NOT;
	Ent (n).set (&qfields::solid, 0.0f);
	// n.velocity = '0 0 0';
	Ent (n).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// n.touch = SUB_Null;
	Ent (n).set (&qfields::touch, G->SUB_Null);
	// n.nextthink = time + xLife;
	Ent (n).set (&qfields::nextthink, G->time + xLife);
	// return n;
	return Ent (n);
}

// vr_nail_test.qc:163
void VR_NLT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_End);
	float t0;
	// if(vr_nlt_g) { VR_AGT_Remove(vr_nlt_g); vr_nlt_g = world; }
	if (G->vr_nlt_g)
	{
		qc::VR_AGT_Remove (G->vr_nlt_g);
		G->vr_nlt_g = G->world;
	}
	// if(vr_nlt_t) { VR_AGT_Remove(vr_nlt_t); vr_nlt_t = world; }
	if (G->vr_nlt_t)
	{
		qc::VR_AGT_Remove (G->vr_nlt_t);
		G->vr_nlt_t = G->world;
	}
	// vr_nlt_player.flags = vr_nlt_player.flags - (vr_nlt_player.flags & FL_NOTARGET);
	t0 = E (G->vr_nlt_player)->flags - (float)((int)E (G->vr_nlt_player)->flags & (int)G->VR_HANDGUARD_MAIN_);
	G->vr_nlt_player.set (&qfields::flags, t0);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_nlt_step = 0;
	G->vr_nlt_step = 0.0f;
	// };
}

// vr_nail_test.qc:195
void VR_NLT_BagShape ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_BagShape);
	int b;
	glm::vec3 a, lo, hi, mid, v0;
	// entity b = vr_nlt_bag;
	b = G->vr_nlt_bag.ofs ();
	// vector a = b.angles;
	a = E (b)->angles;
	// a_x = -a_x; // (an alias model's pitch, as held::axesFromAngles)
	a.x = 0.0f - a.x;
	// makevectors(a);
	bi::makevectors (a);
	// vr_nlt_bx = v_forward;
	G->vr_nlt_bx = G->v_forward;
	// vr_nlt_by = '0 0 0' - v_right;
	G->vr_nlt_by = glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right;
	// vr_nlt_bz = v_up;
	G->vr_nlt_bz = G->v_up;
	// vector lo = drawnbounds(b, 0);
	lo = bi::drawnbounds (Ent (b), 0.0f);
	// vector hi = drawnbounds(b, 1);
	hi = bi::drawnbounds (Ent (b), 1.0f);
	// vector mid = (lo + hi) * 0.5;
	mid = (lo + hi) * 0.5f;
	// vr_nlt_bhalf = (hi - lo) * 0.5;
	G->vr_nlt_bhalf = (hi - lo) * 0.5f;
	// vr_nlt_bhalf_x = max(vr_nlt_bhalf_x, 0.5);
	G->vr_nlt_bhalf.x = qbi::max_ (G->vr_nlt_bhalf.x, 0.5f);
	// vr_nlt_bhalf_y = max(vr_nlt_bhalf_y, 0.5);
	G->vr_nlt_bhalf.y = qbi::max_ (G->vr_nlt_bhalf.y, 0.5f);
	// vr_nlt_bhalf_z = max(vr_nlt_bhalf_z, 0.5);
	G->vr_nlt_bhalf.z = qbi::max_ (G->vr_nlt_bhalf.z, 0.5f);
	// vr_nlt_bmid = b.origin + vr_nlt_bx * mid_x + vr_nlt_by * mid_y + vr_nlt_bz * mid_z;
	v0 = E (b)->origin + (G->vr_nlt_bx * mid.x);
	v0 = v0 + (G->vr_nlt_by * mid.y);
	G->vr_nlt_bmid = v0 + (G->vr_nlt_bz * mid.z);
	// };
}

// vr_nail_test.qc:215
float VR_NLT_BagReach (glm::vec3 s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_BagReach);
	float t0;
	// return vr_nlt_bhalf_x * fabs(vr_nlt_bx * s) + vr_nlt_bhalf_y * fabs(vr_nlt_by * s) + vr_nlt_bhalf_z * fabs(vr_nlt_bz * s);
	t0 = G->vr_nlt_bhalf.x * qbi::fabs (qdot (G->vr_nlt_bx, s));
	t0 = t0 + (G->vr_nlt_bhalf.y * qbi::fabs (qdot (G->vr_nlt_by, s)));
	return t0 + (G->vr_nlt_bhalf.z * qbi::fabs (qdot (G->vr_nlt_bz, s)));
}

// vr_nail_test.qc:221
float VR_NLT_InBag (glm::vec3 p, float xGrow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_InBag);
	float t1 = F (87828); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 d;
	// vector d = p - vr_nlt_bmid;
	d = p - G->vr_nlt_bmid;
	// return fabs(d * vr_nlt_bx) <= vr_nlt_bhalf_x + xGrow && fabs(d * vr_nlt_by) <= vr_nlt_bhalf_y + xGrow &&
	t0 = qbi::fabs (qdot (d, G->vr_nlt_bx)) <= (G->vr_nlt_bhalf.x + xGrow);
	if (QI (t0))
	{
		t1 = qbi::fabs (qdot (d, G->vr_nlt_by)) <= (G->vr_nlt_bhalf.y + xGrow);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// fabs(d * vr_nlt_bz) <= vr_nlt_bhalf_z + xGrow;
		t1 = qbi::fabs (qdot (d, G->vr_nlt_bz)) <= (G->vr_nlt_bhalf.z + xGrow);
	}
	return t0 && t1;
}

// vr_nail_test.qc:228
void VR_NLT_BagTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_BagTouch);
	float t1 = F (87828); // (read before written on a path: the VM's slot)
	float t0;
	int ternary;
	// if(cvar_hget(cvarh_developer) > 1)
	t0 = qbi::cvar_hget (G->cvarh_developer) > 1.0f;
	if (QI (t0))
	{
		// other == vr_nlt_bag ? "the bag" : other.classname, self.origin, vr_nlt_bag.origin));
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
	// if(VR_OwnerSpared(other))
	t0 = qc::VR_OwnerSpared (self, G->other) != 0.0f;
	if (QI (t0))
	{
		// return; // (the player's body overlapping it, as spike_touch: a bag lying near him put the nails' start in him)
		return;
	}
	// if(other == vr_nlt_bag)
	if (G->other == G->vr_nlt_bag)
	{
		// vr_nlt_baghits++;
		G->vr_nlt_baghits = G->vr_nlt_baghits + 1.0f;
		// if(self.vr_nlt_wide) { vr_nlt_bagwide++; }
		if (self->vr_nlt_wide != 0.0f)
		{
			G->vr_nlt_bagwide = G->vr_nlt_bagwide + 1.0f;
		}
		// if(!VR_NLT_InBag(self.origin, 1.5)) { vr_nlt_bagoff++; }
		t0 = qc::VR_NLT_InBag (self->origin, 1.5f);
		if (!QI (t0))
		{
			G->vr_nlt_bagoff = G->vr_nlt_bagoff + 1.0f;
		}
		// if(self.vr_nlt_off == 0 && self.vr_nlt_up == 0) { vr_nlt_hit0 = TRUE; }
		t0 = self->vr_nlt_off == 0.0f;
		if (QI (t0))
		{
			t1 = self->vr_nlt_up == 0.0f;
		}
		if (t0 && t1)
		{
			G->vr_nlt_hit0 = G->TRUE_;
		}
		// if(vr_nlt_axis == 0)
		if (G->vr_nlt_axis == 0.0f)
		{
			// vr_nlt_hitlo = min(vr_nlt_hitlo, self.vr_nlt_off);
			G->vr_nlt_hitlo = qbi::min_ (G->vr_nlt_hitlo, self->vr_nlt_off);
			// vr_nlt_hithi = max(vr_nlt_hithi, self.vr_nlt_off);
			G->vr_nlt_hithi = qbi::max_ (G->vr_nlt_hithi, self->vr_nlt_off);
			// else
			// vr_nlt_uphi = max(vr_nlt_uphi, self.vr_nlt_up);
		}
		else
		{
			G->vr_nlt_uphi = qbi::max_ (G->vr_nlt_uphi, self->vr_nlt_up);
			// else if(vlen(vr_nlt_bag.origin - vr_nlt_bat) > 0.1)
		}
	}
	else
	{
		t0 = qbi::vlen (E (G->vr_nlt_bag)->origin - G->vr_nlt_bat) > 0.100000001f;
		if (QI (t0))
		{
			// vr_nlt_bagthru++; // (it went on, and the bag moved: its shape was met, not its box)
			G->vr_nlt_bagthru = G->vr_nlt_bagthru + 1.0f;
			// vr_nlt_bat = vr_nlt_bag.origin;
			G->vr_nlt_bat = E (G->vr_nlt_bag)->origin;
		}
		// remove(self);
	}
	bi::remove (self);
	// };
}

// vr_nail_test.qc:265
void VR_NLT_BagNail (float xOff, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_BagNail);
	float t2 = F (87828); // (read before written on a path: the VM's slot)
	float back;
	int n, t1;
	glm::vec3 d, v0;
	// vector d = vr_nlt_bmid - vr_nlt_player.origin;
	d = G->vr_nlt_bmid - E (G->vr_nlt_player)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// float back = min(100, vlen(d));
	back = qbi::min_ (100.0f, qbi::vlen (d));
	// entity os = self;
	// self = vr_nlt_player;
	{
		const SelfScope selfScope (G->vr_nlt_player);
		// entity n = launch_spike(vr_nlt_bmid + '0 0 1' * xUp - vr_nlt_dir * back + vr_nlt_side * xOff, vr_nlt_dir);
		v0 = (G->vr_nlt_bmid + (glm::vec3 (0.0f, 0.0f, 1.0f) * xUp)) - (G->vr_nlt_dir * back);
		n = qc::launch_spike (v0 + (G->vr_nlt_side * xOff), G->vr_nlt_dir).ofs ();
		// self = os;
	}
	// n.touch = VR_NLT_BagTouch;
	Ent (n).set (&qfields::touch, G->VR_NLT_BagTouch);
	// n.vr_nlt_off = xOff;
	Ent (n).set (&qfields::vr_nlt_off, xOff);
	// n.vr_nlt_up = xUp;
	Ent (n).set (&qfields::vr_nlt_up, xUp);
	// n.vr_nlt_wide = ((fabs(xOff) > vr_nlt_reach + 1) || (xUp > vr_nlt_reachup + 1));
	t1 = QI (qbi::fabs (xOff) > (G->vr_nlt_reach + 1.0f));
	if (!t1)
	{
		t2 = xUp > (G->vr_nlt_reachup + 1.0f);
	}
	t1 = QI (QF (t1) || t2);
	Ent (n).set (&qfields::vr_nlt_wide, QF (t1));
	// vr_nlt_frames = 2; // (the step's safety net is per nail: past the bag one flies on to a far wall, 44 of them over 16 s)
	G->vr_nlt_frames = 2.0f;
	// };
}

// vr_nail_test.qc:281
float VR_NLT_BagLeft ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_BagLeft);
	float c;
	int e;
	// float c = 0;
	c = 0.0f;
	// entity e = find(world, classname, "spike");
	e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	// while(e) { if(e.touch == VR_NLT_BagTouch) { c++; } e = find(e, classname, "spike"); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		if (E (e)->touch == G->VR_NLT_BagTouch)
		{
			c = c + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
	}
	// return c;
	return c;
}

// vr_nail_test.qc:289
void VR_NLT_BagStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_BagStep);
	float t0, t1;
	int os, nb, b, ternary;
	// if(vr_nlt_frames == 1)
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
		// makevectors('0 1 0' * vr_nlt_player.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->vr_nlt_player)->angles.y);
		// traceline(vr_nlt_player.origin, vr_nlt_player.origin + v_forward * 160, TRUE, vr_nlt_player);
		bi::traceline (E (G->vr_nlt_player)->origin,
		               E (G->vr_nlt_player)->origin + (G->v_forward * 160.0f),
		               G->TRUE_,
		               G->vr_nlt_player);
		// entity os = self;
		os = G->self.ofs ();
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// setorigin(self, trace_endpos - v_forward * 24 + '0 0 24');
		bi::setorigin (G->self, (G->trace_endpos - (G->v_forward * 24.0f)) + glm::vec3 (0.0f, 0.0f, 24.0f));
		// self.flags = FL_MONSTER;
		game::self ().set (&qfields::flags, G->FL_MONSTER_);
		// self.ammo_shells = 5;
		game::self ().set (&qfields::ammo_shells, 5.0f);
		// DropBackpack();
		qc::DropBackpack (game::self ());
		// remove(self);
		bi::remove (G->self);
		// self = os;
		G->self = Ent (os);
		// vr_nlt_bag = world;
		G->vr_nlt_bag = G->world;
		// entity nb = find(world, model, "progs/backpack.mdl");
		nb = bi::find (G->world, fld::model, qstr::progs_backpack_mdl).ofs ();
		// while(nb) { vr_nlt_bag = nb; nb = find(nb, model, "progs/backpack.mdl"); }
		for (;;)
		{
			frame.loop ();
			if (!nb)
				break;
			G->vr_nlt_bag = Ent (nb);
			nb = bi::find (Ent (nb), fld::model, qstr::progs_backpack_mdl).ofs ();
		}
		// vr_nlt_settled = 0;
		G->vr_nlt_settled = 0.0f;
		// if(!vr_nlt_bag)
		if (!G->vr_nlt_bag)
		{
			// VR_Test_Check(FALSE, "a lying backpack: none dropped");
			qc::VR_Test_Check (G->cVR_OffHand, qstr::a_lying_backpack_none_dropped);
			// VR_NLT_End();
			qc::VR_NLT_End ();
		}
		// return;
		return;
	}
	// entity b = vr_nlt_bag;
	b = G->vr_nlt_bag.ofs ();
	// if(vr_nlt_settled < 30)
	if (G->vr_nlt_settled < 30.0f)
	{
		// if((b.flags & FL_ONGROUND) && vlen(b.velocity) < 1) { vr_nlt_settled++; } else { vr_nlt_settled = 0; }
		t0 = (float)((int)E (b)->flags & (int)G->FL_ONGROUND_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = qbi::vlen (E (b)->velocity) < 1.0f;
		}
		if (t0 && t1)
		{
			G->vr_nlt_settled = G->vr_nlt_settled + 1.0f;
		}
		else
		{
			G->vr_nlt_settled = 0.0f;
			// if(vr_nlt_settled == 30)
		}
		if (G->vr_nlt_settled == 30.0f)
		{
			// VR_NLT_BagShape();
			qc::VR_NLT_BagShape ();
			// vr_nlt_dir = vr_nlt_bmid - vr_nlt_player.origin;
			G->vr_nlt_dir = G->vr_nlt_bmid - E (G->vr_nlt_player)->origin;
			// vr_nlt_dir_z = 0;
			G->vr_nlt_dir.z = 0.0f;
			// vr_nlt_dir = normalize(vr_nlt_dir);
			G->vr_nlt_dir = qbi::normalize (G->vr_nlt_dir);
			// vr_nlt_side = '0 0 0';
			G->vr_nlt_side = glm::vec3 (0.0f, 0.0f, 0.0f);
			// vr_nlt_side_x = -vr_nlt_dir_y;
			G->vr_nlt_side.x = 0.0f - G->vr_nlt_dir.y;
			// vr_nlt_side_y = vr_nlt_dir_x;
			G->vr_nlt_side.y = G->vr_nlt_dir.x;
			// vr_nlt_reach = VR_NLT_BagReach(vr_nlt_side);
			G->vr_nlt_reach = qc::VR_NLT_BagReach (G->vr_nlt_side);
			// vr_nlt_reachup = VR_NLT_BagReach('0 0 1');
			G->vr_nlt_reachup = qc::VR_NLT_BagReach (glm::vec3 (0.0f, 0.0f, 1.0f));
			// vr_nlt_bat = b.origin;
			G->vr_nlt_bat = E (b)->origin;
			// vr_nlt_axis = 0;
			G->vr_nlt_axis = 0.0f;
			// vr_nlt_k = -30;
			G->vr_nlt_k = -30.0f;
			// vr_nlt_hitlo = 1000;
			G->vr_nlt_hitlo = 1000.0f;
			// vr_nlt_hithi = -1000;
			G->vr_nlt_hithi = -1000.0f;
			// vr_nlt_uphi = -1000;
			G->vr_nlt_uphi = -1000.0f;
			// vr_nlt_hit0 = FALSE;
			G->vr_nlt_hit0 = G->cVR_OffHand;
			// vr_nlt_baghits = vr_nlt_bagwide = vr_nlt_bagoff = vr_nlt_bagthru = 0;
			G->vr_nlt_bagthru = 0.0f;
			G->vr_nlt_bagoff = 0.0f;
			G->vr_nlt_bagwide = 0.0f;
			G->vr_nlt_baghits = 0.0f;
			// b.origin, b.angles, vr_nlt_bmid, vr_nlt_bhalf));
			bi::dprint (
			    bi::sprintf (qstr::nailtest_the_backpack_lies_at_v, E (b)->origin, E (b)->angles, G->vr_nlt_bmid, G->vr_nlt_bhalf));
		}
		// return;
		return;
	}
	// if(VR_NLT_BagLeft())
	t0 = qc::VR_NLT_BagLeft () != 0.0f;
	if (QI (t0))
	{
		// return; // (its nail still flying)
		return;
	}
	// if(vr_nlt_axis == 0 && vr_nlt_k <= 30)
	t1 = G->vr_nlt_k <= 30.0f;
	if ((G->vr_nlt_axis == 0.0f) && t1)
	{
		// VR_NLT_BagNail(vr_nlt_k, 0);
		qc::VR_NLT_BagNail (G->vr_nlt_k, 0.0f);
		// vr_nlt_k += 2;
		G->vr_nlt_k = G->vr_nlt_k + 2.0f;
		// return;
		return;
	}
	// if(vr_nlt_axis == 0)
	if (G->vr_nlt_axis == 0.0f)
	{
		// vr_nlt_axis = 1;
		G->vr_nlt_axis = 1.0f;
		// vr_nlt_k = 0;
		G->vr_nlt_k = 0.0f;
	}
	// if(vr_nlt_k <= 24)
	if (G->vr_nlt_k <= 24.0f)
	{
		// VR_NLT_BagNail(0, vr_nlt_k);
		qc::VR_NLT_BagNail (0.0f, G->vr_nlt_k);
		// vr_nlt_k += 2;
		G->vr_nlt_k = G->vr_nlt_k + 2.0f;
		// return;
		return;
	}
	// VR_Test_Check(vr_nlt_hit0 && vr_nlt_bagwide == 0 && vr_nlt_hitlo >= -vr_nlt_reach - 1 && vr_nlt_hithi <= vr_nlt_reach + 1,
	t0 = G->vr_nlt_hit0 && (G->vr_nlt_bagwide == 0.0f);
	if (QI (t0))
	{
		t1 = G->vr_nlt_hitlo >= ((0.0f - G->vr_nlt_reach) - 1.0f);
	}
	t0 = (t0 && t1) && G->vr_nlt_hithi <= (G->vr_nlt_reach + 1.0f);
	// vr_nlt_hitlo, vr_nlt_hithi, vr_nlt_hit0 ? "met" : "MISSED", vr_nlt_reach, vr_nlt_bagwide));
	t1 = G->vr_nlt_hit0 != 0.0f;
	if (QI (t1))
	{
		ternary = qstr::met.id ();
	}
	else
	{
		ternary = qstr::missed.id ();
	}
	bi::sprintf (qstr::a_lying_backpack_the_nails_across, G->vr_nlt_hitlo, G->vr_nlt_hithi, ternary, G->vr_nlt_reach, G->vr_nlt_bagwide);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(vr_nlt_uphi >= 0 && vr_nlt_uphi <= vr_nlt_reachup + 1,
	t0 = G->vr_nlt_uphi >= 0.0f && G->vr_nlt_uphi <= (G->vr_nlt_reachup + 1.0f);
	// vr_nlt_reachup));
	bi::sprintf (qstr::a_lying_backpack_the_nails_over, G->vr_nlt_uphi, G->vr_nlt_reachup);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(vr_nlt_baghits > 0 && vr_nlt_bagoff == 0,
	t1 = G->vr_nlt_bagoff == 0.0f;
	t0 = (G->vr_nlt_baghits > 0.0f) && t1;
	// sprintf("a lying backpack: each nail met it at its drawn box (%g of %g away from it)", vr_nlt_bagoff, vr_nlt_baghits));
	bi::sprintf (qstr::a_lying_backpack_each_nail_met, G->vr_nlt_bagoff, G->vr_nlt_baghits);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(vr_nlt_bagthru == 0 && vlen(b.origin - vr_nlt_bat) <= 0.1,
	t0 = G->vr_nlt_bagthru == 0.0f && qbi::vlen (E (b)->origin - G->vr_nlt_bat) <= 0.100000001f;
	// sprintf("a lying backpack: no nail flew on through it having pushed it (%g did)", vr_nlt_bagthru));
	bi::sprintf (qstr::a_lying_backpack_no_nail_flew, G->vr_nlt_bagthru);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// remove(b);
	bi::remove (Ent (b));
	// vr_nlt_bag = world;
	G->vr_nlt_bag = G->world;
	// VR_NLT_End();
	qc::VR_NLT_End ();
	// };
}

// vr_nail_test.qc:386
void VR_NLT_WoundStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NLT_WoundStep);
	float t2 = F (87828); // (read before written on a path: the VM's slot)
	float c, ternary, k, blood, t0;
	int t, n, ternary_77503, nm, ternary_77511, ternary_77514;
	glm::vec3 chest, d, v0;
	// float c = vr_nlt_case;
	c = G->vr_nlt_case;
	// entity t = vr_nlt_t;
	t = G->vr_nlt_t.ofs ();
	// if(vr_nlt_frames == 2)
	if (G->vr_nlt_frames == 2.0f)
	{
		// if(c == 4 && !vr_have_lava)
		if ((c == 4.0f) && (!G->vr_have_lava))
		{
			// dprint("nailtest: no lava nails here (Dissolution of Eternity): the lava nail's case skipped\n");
			bi::dprint (qstr::nailtest_no_lava_nails_here_dissolution);
			// VR_NLT_End();
			qc::VR_NLT_End ();
			// return;
			return;
		}
		// t.health = 1000; // (it lives through every nail)
		Ent (t).set (&qfields::health, 1000.0f);
		// if(t.burn_fire) { VR_Burn_Out(t.burn_fire, "the nail test's next case"); }
		if (E (t)->burn_fire)
		{
			qc::VR_Burn_Out (E (t)->burn_fire, qstr::the_nail_test_s_next_case);
		}
		// vr_nlt_wsent = vr_wound_sent;
		G->vr_nlt_wsent = G->vr_wound_sent;
		// vr_nlt_bsent = vr_blood_sent;
		G->vr_nlt_bsent = G->vr_blood_sent;
		// vr_wound_lastkind = 0;
		G->vr_wound_lastkind = 0.0f;
		// VR_NLT_Fire(c == 4 ? 0 : c);
		if (c == 4.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = c;
		}
		qc::VR_NLT_Fire (ternary);
		// entity n = vr_nlt_nail;
		n = G->vr_nlt_nail.ofs ();
		// if(!n)
		if (!n)
		{
			// VR_Test_Check(FALSE, sprintf("wounds: %s: no nail", c == 4 ? "a lava nail" : VR_NLT_CaseName(c)));
			if (c == 4.0f)
			{
				ternary_77503 = qstr::a_lava_nail.id ();
			}
			else
			{
				ternary_77503 = qc::VR_NLT_CaseName (c).id ();
			}
			bi::sprintf (qstr::wounds_s_no_nail, ternary_77503);
			qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
			// vr_nlt_frames = 100;
			G->vr_nlt_frames = 100.0f;
			// return;
			return;
		}
		// vector chest = (t.absmin + t.absmax) * 0.5 + '0 0 6';
		chest = ((E (t)->absmin + E (t)->absmax) * 0.5f) + glm::vec3 (0.0f, 0.0f, 6.0f);
		// vector d = chest - vr_nlt_player.origin;
		d = chest - E (G->vr_nlt_player)->origin;
		// d_z = 0;
		d.z = 0.0f;
		// d = normalize(d);
		d = qbi::normalize (d);
		// setorigin(n, chest - d * 48);
		bi::setorigin (Ent (n), chest - (d * 48.0f));
		// n.velocity = d * vlen(n.velocity);
		v0 = d * qbi::vlen (E (n)->velocity);
		Ent (n).set (&qfields::velocity, v0);
		// n.angles = vectoangles(n.velocity);
		Ent (n).set (&qfields::angles, bi::vectoangles (E (n)->velocity));
		// if(c == 4) { VR_Burn_NailToLava(n, n.origin, n); }
		if (c == 4.0f)
		{
			qc::VR_Burn_NailToLava (Ent (n), E (n)->origin, Ent (n));
		}
		// vr_nlt_nclass = n.classname;
		G->vr_nlt_nclass = E (n)->classname;
		// return;
		return;
	}
	// if(vr_nlt_frames < 3)
	if (G->vr_nlt_frames < 3.0f)
	{
		// return;
		return;
	}
	// if(vr_nlt_nail.classname == "spike" || vr_nlt_nail.classname == "lava_spike") // (still flying: freed, it has none)
	t0 = QCPP_SEQ (E (G->vr_nlt_nail)->classname, qstr::spike);
	if (!QI (t0))
	{
		t2 = QCPP_SEQ (E (G->vr_nlt_nail)->classname, qstr::lava_spike);
	}
	if (t0 || t2)
	{
		// vr_nlt_nclass = vr_nlt_nail.classname;
		G->vr_nlt_nclass = E (G->vr_nlt_nail)->classname;
	}
	// if(vr_wound_sent == vr_nlt_wsent && vr_nlt_frames < 60)
	t2 = G->vr_nlt_frames < 60.0f;
	if ((G->vr_wound_sent == G->vr_nlt_wsent) && t2)
	{
		// return; // (in flight)
		return;
	}
	// string nm = c == 4 ? "a lava nail" : VR_NLT_CaseName(c);
	if (c == 4.0f)
	{
		ternary_77511 = qstr::a_lava_nail.id ();
	}
	else
	{
		ternary_77511 = qc::VR_NLT_CaseName (c).id ();
	}
	nm = ternary_77511;
	// float k = vr_wound_lastkind;
	k = G->vr_wound_lastkind;
	// float blood = vr_blood_sent - vr_nlt_bsent;
	blood = G->vr_blood_sent - G->vr_nlt_bsent;
	// if(vr_nlt_frames < 100)
	if (G->vr_nlt_frames < 100.0f)
	{
		// vr_nlt_nclass, c == 3 ? "the armed grunt" : "the player", k, blood, t.burn_fire != world, t.health));
		if (c == 3.0f)
		{
			ternary_77514 = qstr::the_armed_grunt.id ();
		}
		else
		{
			ternary_77514 = qstr::the_player.id ();
		}
		bi::dprint (bi::sprintf (qstr::nailtest_wounds_s_s_owner_s,
		                         nm,
		                         G->vr_nlt_nclass,
		                         ternary_77514,
		                         k,
		                         blood,
		                         float (E (t)->burn_fire != G->world),
		                         E (t)->health));
		// if(c == 4)
		if (c == 4.0f)
		{
			// VR_Test_Check(k == QVR_WOUND_BURN, sprintf("wounds: %s burns (wound kind %g, want %g)", nm, k, QVR_WOUND_BURN));
			t0 = k == G->AID_LAVA_NAILS_;
			bi::sprintf (qstr::wounds_s_burns_wound_kind_g, nm, k, G->AID_LAVA_NAILS_);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// VR_Test_Check(vr_wound_sent > vr_nlt_wsent, sprintf("wounds: %s struck (a wound event)", nm));
		}
		else
		{
			t0 = G->vr_wound_sent > G->vr_nlt_wsent;
			bi::sprintf (qstr::wounds_s_struck_a_wound_event, nm);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(k == QVR_WOUND_NAIL, sprintf("wounds: %s dents and bleeds (wound kind %g, want %g)", nm, k,
			t0 = k == G->VR_ATT_DAGGER_;
			// QVR_WOUND_NAIL));
			bi::sprintf (qstr::wounds_s_dents_and_bleeds_wound, nm, k, G->VR_ATT_DAGGER_);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(blood > 0, sprintf("wounds: %s spawned blood (+%g)", nm, blood));
			t0 = blood > 0.0f;
			bi::sprintf (qstr::wounds_s_spawned_blood_g, nm, blood);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_nlt_nclass == "spike" && t.burn_fire == world,
			t0 = QCPP_SEQ (G->vr_nlt_nclass, qstr::spike) && E (t)->burn_fire == G->world;
			// sprintf("wounds: %s not burnt (nail %s, on fire %g)", nm, vr_nlt_nclass, t.burn_fire != world));
			bi::sprintf (qstr::wounds_s_not_burnt_nail_s, nm, G->vr_nlt_nclass, float (E (t)->burn_fire != G->world));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// vr_nlt_nail = world;
		}
	}
	G->vr_nlt_nail = G->world;
	// vr_nlt_case++;
	G->vr_nlt_case = G->vr_nlt_case + 1.0f;
	// vr_nlt_frames = 0;
	G->vr_nlt_frames = 0.0f;
	// if(vr_nlt_case > 4)
	if (G->vr_nlt_case > 4.0f)
	{
		// VR_NLT_End();
		qc::VR_NLT_End ();
	}
	// };
}

// vr_nail_test.qc:466
void VR_NailTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailTest_Frame);
	float req, s, flown, want, ternary, before, ternary_77508, r, lim, t0;
	int ternary_77511, e, nx, t1;
	glm::vec3 eye, at, v0;
	// float req = cvar_hget(cvarh_vr_nail_test);
	req = qbi::cvar_hget (G->cvarh_vr_nail_test);
	// if(req)
	if (req != 0.0f)
	{
		// cvar_set("vr_nail_test", "0");
		bi::cvar_set (qstr::vr_nail_test, qstr::n0);
		// vr_nlt_player = VR_Player();
		G->vr_nlt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// if(!vr_nlt_player) { dprint("nailtest: no player\n"); return; }
		if (!G->vr_nlt_player)
		{
			bi::dprint (qstr::nailtest_no_player_nl);
			return;
		}
		// if(req == 2)
		if (req == 2.0f)
		{
			// makevectors(vr_nlt_player.v_angle);
			bi::makevectors (E (G->vr_nlt_player)->v_angle);
			// vector eye = vr_nlt_player.origin + vr_nlt_player.view_ofs + v_forward * 40;
			v0 = E (G->vr_nlt_player)->origin + E (G->vr_nlt_player)->view_ofs;
			eye = v0 + (G->v_forward * 40.0f);
			// VR_NLT_Hang("progs/spike.mdl", eye - v_right * 8, v_right, 30);
			qc::VR_NLT_Hang (qstr::progs_spike_mdl, eye - (G->v_right * 8.0f), G->v_right, 30.0f);
			// VR_NLT_Hang("progs/s_spike.mdl", eye, v_right, 30);
			qc::VR_NLT_Hang (qstr::progs_s_spike_mdl, eye, G->v_right, 30.0f);
			// if(vr_have_lava) { VR_NLT_Hang("progs/lspike.mdl", eye + v_right * 8, v_right, 30); }
			if (G->vr_have_lava != 0.0f)
			{
				qc::VR_NLT_Hang (qstr::progs_lspike_mdl, eye + (G->v_right * 8.0f), G->v_right, 30.0f);
			}
			// dprint(sprintf("nailtest: nails hung before your eyes (vr_nail_scale %g)\n", cvar_hget(cvarh_vr_nail_scale)));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_nail_scale);
			bi::dprint (bi::sprintf (qstr::nailtest_nails_hung_before_your_eyes, F (OFS_RETURN)));
			// return;
			return;
		}
		// VR_Test_Begin("nailtest");
		qc::VR_Test_Begin (qstr::nailtest);
		// if(req == 3)
		if (req == 3.0f)
		{
			// vr_nlt_step = 4;
			G->vr_nlt_step = 4.0f;
			// vr_nlt_frames = 0;
			G->vr_nlt_frames = 0.0f;
			// return;
			return;
		}
		// if(req == 4)
		if (req == 4.0f)
		{
			// vr_nlt_player.flags = vr_nlt_player.flags | FL_NOTARGET;
			G->vr_nlt_player.set (&qfields::flags, (float)((int)E (G->vr_nlt_player)->flags | (int)G->VR_HANDGUARD_MAIN_));
			// vr_npt_player = vr_nlt_player;
			G->vr_npt_player = G->vr_nlt_player;
			// vr_nlt_g = VR_NPT_Grunt(400, WID_NAILGUN, 0); // (the armed grunt whose nail is the enemy's)
			G->vr_nlt_g = qc::VR_NPT_Grunt (400.0f, 6.0f, 0.0f);
			// vr_nlt_t = VR_NPT_Grunt(200, -1, 0);          // (the one they strike)
			G->vr_nlt_t = qc::VR_NPT_Grunt (200.0f, -1.0f, 0.0f);
			// makevectors('0 1 0' * vr_nlt_player.angles_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->vr_nlt_player)->angles.y);
			// setorigin(vr_nlt_g, vr_nlt_g.origin + v_right * 96); // (aside: the other one in its way would hold its fire)
			bi::setorigin (G->vr_nlt_g, E (G->vr_nlt_g)->origin + (G->v_right * 96.0f));
			// vr_nlt_case = 0;
			G->vr_nlt_case = 0.0f;
			// vr_nlt_step = 10;
			G->vr_nlt_step = 10.0f;
			// vr_nlt_frames = -10;
			G->vr_nlt_frames = -10.0f;
			// return;
			return;
		}
		// vr_nlt_player.flags = vr_nlt_player.flags | FL_NOTARGET;
		G->vr_nlt_player.set (&qfields::flags, (float)((int)E (G->vr_nlt_player)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_npt_player = vr_nlt_player; // (VR_NPT_Grunt's: vr_nailpistol_test.qc)
		G->vr_npt_player = G->vr_nlt_player;
		// vr_nlt_g = VR_NPT_Grunt(400, WID_NAILGUN, 0);
		G->vr_nlt_g = qc::VR_NPT_Grunt (400.0f, 6.0f, 0.0f);
		// vr_nlt_case = 0;
		G->vr_nlt_case = 0.0f;
		// vr_nlt_step = 1;
		G->vr_nlt_step = 1.0f;
		// vr_nlt_frames = -10; // (the main hand's pose settled first)
		G->vr_nlt_frames = -10.0f;
		// localcmd("vr_mock_hand main 0.03 1.69 -0.20 70 0 0\n"); // (level, at the eye: the nail pistol's aim test's sight picture)
		bi::localcmd (qstr::vr_mock_hand_main_0_03);
		// dprint(sprintf("nailtest: vr_nail_speed %g, vr_nailpistol_speed %g, vr_nail_scale %g\n", cvar_hget(cvarh_vr_nail_speed),
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_nail_speed);
		// cvar_hget(cvarh_vr_nailpistol_speed), cvar_hget(cvarh_vr_nail_scale)));
		t0 = F (OFS_RETURN);
		t1 = QI (qbi::cvar_hget (G->cvarh_vr_nailpistol_speed));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_nail_scale);
		bi::dprint (bi::sprintf (qstr::nailtest_vr_nail_speed_g_vr, t0, t1, F (OFS_RETURN)));
		// return;
		return;
	}
	// if(!vr_nlt_step)
	if (!QI (G->vr_nlt_step))
	{
		// return;
		return;
	}
	// vr_nlt_frames++;
	G->vr_nlt_frames = G->vr_nlt_frames + 1.0f;
	// float s = vr_nlt_step;
	s = G->vr_nlt_step;
	// if(vr_nlt_frames > 1200)
	if (G->vr_nlt_frames > 1200.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out (step %g)", s));
		bi::sprintf (qstr::timed_out_step_g, s);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_NLT_End();
		qc::VR_NLT_End ();
		// return;
		return;
	}
	// if(s == 1)
	if (s == 1.0f)
	{
		// if(vr_nlt_frames == 2)
		if (G->vr_nlt_frames == 2.0f)
		{
			// VR_NLT_Fire(vr_nlt_case);
			qc::VR_NLT_Fire (G->vr_nlt_case);
			// if(!vr_nlt_nail)
			if (!G->vr_nlt_nail)
			{
				// VR_Test_Check(FALSE, sprintf("%s: no nail", VR_NLT_CaseName(vr_nlt_case)));
				I (OFS_RETURN) = qc::VR_NLT_CaseName (G->vr_nlt_case).id ();
				bi::sprintf (qstr::s_no_nail, F (OFS_RETURN));
				qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
				// vr_nlt_frames = 6;
				G->vr_nlt_frames = 6.0f;
			}
			// else if(vr_nlt_frames == 3 && vr_nlt_nail)
		}
		else if ((G->vr_nlt_frames == 3.0f) && G->vr_nlt_nail.bits ())
		{
			// vr_nlt_o1 = vr_nlt_nail.origin;
			G->vr_nlt_o1 = E (G->vr_nlt_nail)->origin;
			// vr_nlt_t1 = time;
			G->vr_nlt_t1 = G->time;
			// else if(vr_nlt_frames == 5 && vr_nlt_nail)
		}
		else if ((G->vr_nlt_frames == 5.0f) && G->vr_nlt_nail.bits ())
		{
			// float flown = vlen(vr_nlt_nail.origin - vr_nlt_o1) / max(0.001, time - vr_nlt_t1);
			F (OFS_RETURN) = qbi::vlen (E (G->vr_nlt_nail)->origin - G->vr_nlt_o1);
			F (OFS_PARM0) = 0.00100000005f;
			F (OFS_PARM1) = G->time - G->vr_nlt_t1;
			t0 = F (OFS_RETURN);
			QCPP_BUILTIN (774952, 2, 58); // max
			flown = t0 / F (OFS_RETURN);
			// float want = vr_nlt_case == 2 ? cvar_hget(cvarh_vr_nailpistol_speed) : cvar_hget(cvarh_vr_nail_speed);
			if (G->vr_nlt_case == 2.0f)
			{
				t0 = qbi::cvar_hget (G->cvarh_vr_nailpistol_speed);
				ternary = t0;
			}
			else
			{
				ternary = qbi::cvar_hget (G->cvarh_vr_nail_speed);
			}
			want = ternary;
			// Reference flight speeds before the 35% increase.
			if (G->vr_nlt_case == 2.0f)
			{
				ternary_77508 = 3530.0f;
			}
			else
			{
				ternary_77508 = 2375.0f;
			}
			before = ternary_77508;
			// float r = flown / before;
			r = flown / before;
			// VR_Test_Check(fabs(flown - want) <= want * 0.01 && r >= 1.34 && r <= 1.36,
			t0 = (qbi::fabs (flown - want) <= (want * 0.00999999978f)) && (r >= 1.34f);
			t0 = t0 && (r <= 1.36f);
			// sprintf("%s: %.0f u/s flown (setting %g; before %g: x%.3f, want x1.34..1.36)", VR_NLT_CaseName(vr_nlt_case),
			I (OFS_RETURN) = qc::VR_NLT_CaseName (G->vr_nlt_case).id ();
			// flown, want, before, r));
			bi::sprintf (qstr::s_0f_u_s_flown_setting, F (OFS_RETURN), flown, want, before, r);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// remove(vr_nlt_nail);
			bi::remove (G->vr_nlt_nail);
			// vr_nlt_nail = world;
			G->vr_nlt_nail = G->world;
		}
		// if(vr_nlt_frames >= 6)
		if (!(G->vr_nlt_frames >= 6.0f))
		{
			return;
		}
		// vr_nlt_case++;
		G->vr_nlt_case = G->vr_nlt_case + 1.0f;
		// vr_nlt_frames = 0;
		G->vr_nlt_frames = 0.0f;
		// if(vr_nlt_case > 3)
		if (!(G->vr_nlt_case > 3.0f))
		{
			return;
		}
		// VR_AGT_Remove(vr_nlt_g);
		qc::VR_AGT_Remove (G->vr_nlt_g);
		// vr_nlt_g = VR_NPT_Grunt(256, -1, 0);
		G->vr_nlt_g = qc::VR_NPT_Grunt (256.0f, -1.0f, 0.0f);
		// VR_NLT_Next();
		qc::VR_NLT_Next ();
		// };
		return;
	}
	// else if(s == 2)
	if (s == 2.0f)
	{
		// if(vr_nlt_frames == 1)
		if (G->vr_nlt_frames == 1.0f)
		{
			// vr_nlt_hitlo = 1000;
			G->vr_nlt_hitlo = 1000.0f;
			// vr_nlt_hithi = -1000;
			G->vr_nlt_hithi = -1000.0f;
			// vr_nlt_hit0 = FALSE;
			G->vr_nlt_hit0 = G->cVR_OffHand;
			// vr_nlt_k = -30;
			G->vr_nlt_k = -30.0f;
			// else if(VR_NLT_SweepLeft())
			return;
		}
		t0 = qc::VR_NLT_SweepLeft () != 0.0f;
		if (QI (t0))
		{
			// else if(vr_nlt_k <= 30)
			return;
		}
		if (G->vr_nlt_k <= 30.0f)
		{
			// VR_NLT_SweepNail(vr_nlt_k);
			qc::VR_NLT_SweepNail (G->vr_nlt_k);
			// vr_nlt_k += 2;
			G->vr_nlt_k = G->vr_nlt_k + 2.0f;
			// else
			return;
		}
		// float lim = 16 + cvar_hget(cvarh_vr_hit_tolerance_guns);
		lim = 16.0f + qbi::cvar_hget (G->cvarh_vr_hit_tolerance_guns);
		// VR_Test_Check(vr_nlt_hit0 && vr_nlt_hitlo >= -lim && vr_nlt_hithi <= lim,
		t0 = G->vr_nlt_hit0 != 0.0f;
		if (QI (t0))
		{
			t0 = G->vr_nlt_hitlo >= (0.0f - lim);
		}
		t0 = (G->vr_nlt_hit0 && t0) && (G->vr_nlt_hithi <= lim);
		// vr_nlt_hitlo, vr_nlt_hithi, vr_nlt_hit0 ? "met" : "MISSED", lim));
		if (G->vr_nlt_hit0 != 0.0f)
		{
			ternary_77511 = qstr::met.id ();
		}
		else
		{
			ternary_77511 = qstr::missed.id ();
		}
		bi::sprintf (qstr::precise_hits_its_model_the_nails, G->vr_nlt_hitlo, G->vr_nlt_hithi, ternary_77511, lim);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_nlt_frames = 0;
		G->vr_nlt_frames = 0.0f;
		// VR_AGT_Remove(vr_nlt_g);
		qc::VR_AGT_Remove (G->vr_nlt_g);
		// vr_nlt_g = world;
		G->vr_nlt_g = G->world;
		// VR_NLT_Next();
		qc::VR_NLT_Next ();
		// };
		return;
	}
	// else if(s == 3)
	if (s == 3.0f)
	{
		// if(vr_nlt_frames == 1)
		if (G->vr_nlt_frames == 1.0f)
		{
			// makevectors('0 1 0' * vr_nlt_player.angles_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->vr_nlt_player)->angles.y);
			// vector at = vr_nlt_player.origin + v_forward * 64 + '0 0 16';
			at = (E (G->vr_nlt_player)->origin + (G->v_forward * 64.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
			// VR_NLT_Hang("progs/spike.mdl", at - v_right * 8, v_right, 2);
			qc::VR_NLT_Hang (qstr::progs_spike_mdl, at - (G->v_right * 8.0f), G->v_right, 2.0f);
			// VR_NLT_Hang("progs/s_spike.mdl", at + v_right * 8, v_right, 2);
			qc::VR_NLT_Hang (qstr::progs_s_spike_mdl, at + (G->v_right * 8.0f), G->v_right, 2.0f);
			// else if(vr_nlt_frames == 4)
			return;
		}
		if (G->vr_nlt_frames == 4.0f)
		{
			// dprint(sprintf("nailtest: the nails' drawn size (vr_nail_scale %g; 1 before):\n", cvar_hget(cvarh_vr_nail_scale)));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_nail_scale);
			bi::dprint (bi::sprintf (qstr::nailtest_the_nails_drawn_size_vr, F (OFS_RETURN)));
			// localcmd(sprintf("vr_debug_box3d 1; vr_physics_list spike; vr_debug_box3d %g\n", cvar_hget(cvarh_vr_debug_box3d)));
			bi::localcmd (bi::sprintf (qstr::vr_debug_box3d_1_vr_physics, qbi::cvar_hget (G->cvarh_vr_debug_box3d)));
			// else if(vr_nlt_frames == 7)
			return;
		}
		if (!(G->vr_nlt_frames == 7.0f))
		{
			return;
		}
		// entity e = find(world, classname, "spike");
		e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
		// while(e) { entity nx = find(e, classname, "spike"); if(e.movetype == MOVETYPE_NONE) { remove(e); } e = nx; }
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			nx = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
			if (E (e)->movetype == G->cVR_OffHand)
			{
				bi::remove (Ent (e));
			}
			e = nx;
		}
		// VR_NLT_Next();
		qc::VR_NLT_Next ();
		// };
		return;
	}
	// else if(s == 4)
	if (s == 4.0f)
	{
		// VR_NLT_BagStep();
		qc::VR_NLT_BagStep ();
		// };
		return;
	}
	// else if(s == 10)
	if (s == 10.0f)
	{
		// VR_NLT_WoundStep();
		qc::VR_NLT_WoundStep ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_NLT_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_NLT_Next ();
	QCPP_DONEG ();
}
void VR_NLT_MarkSpikes ()
{
	float* const qg = qcvm->globals;
	qc::VR_NLT_MarkSpikes ();
	QCPP_DONEG ();
}
void VR_NLT_NewSpike ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_NLT_NewSpike ().ofs ();
}
void VR_NLT_Fire ()
{
	float* const qg = qcvm->globals;
	qc::VR_NLT_Fire (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_NLT_CaseName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_NLT_CaseName (F (OFS_PARM0)).id ();
}
void VR_NLT_NailTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_NLT_NailTouch (game::self ());
	QCPP_DONEG ();
}
void VR_NLT_SweepLeft ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NLT_SweepLeft ();
}
void VR_NLT_SweepNail ()
{
	float* const qg = qcvm->globals;
	qc::VR_NLT_SweepNail (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_NLT_Hang ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_NLT_Hang (Str (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3)).ofs ();
}
void VR_NLT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_NLT_End ();
	QCPP_DONEG ();
}
void VR_NLT_BagShape ()
{
	float* const qg = qcvm->globals;
	qc::VR_NLT_BagShape ();
	QCPP_DONEG ();
}
void VR_NLT_BagReach ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NLT_BagReach (QV (OFS_PARM0));
}
void VR_NLT_InBag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NLT_InBag (QV (OFS_PARM0), F (OFS_PARM1));
}
void VR_NLT_BagTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_NLT_BagTouch (game::self ());
	QCPP_DONEG ();
}
void VR_NLT_BagNail ()
{
	float* const qg = qcvm->globals;
	qc::VR_NLT_BagNail (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_NLT_BagLeft ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NLT_BagLeft ();
}
void VR_NLT_BagStep ()
{
	float* const qg = qcvm->globals;
	qc::VR_NLT_BagStep ();
	QCPP_DONEG ();
}
void VR_NLT_WoundStep ()
{
	float* const qg = qcvm->globals;
	qc::VR_NLT_WoundStep ();
	QCPP_DONEG ();
}
void VR_NailTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_NailTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
