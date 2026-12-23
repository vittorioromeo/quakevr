// vr_armedgrunt_muzzle_test.cpp -- the game code of QuakeC's vr_armedgrunt_muzzle_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_muzzle_test.h"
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
constexpr int vr_agmz_seen = 4268;
constexpr int wi_clip = 138;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGMZ_Case = 21604;
constexpr int VR_AGMZ_Fire = 21605;
constexpr int VR_AGMZ_Barrel = 21606;
constexpr int VR_AGMZ_Frame = 21607;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm barrel_s_drawn_off_its_pose {75234}; // "barrel %s: drawn off its pose: at rest right %.1f deg, le..."
constexpr game::StrImm barrel_s_g_frames_after_its {75233}; // "barrel %s: %g frames after its shots, off you: right %.1f..."
constexpr game::StrImm death_knight {59054}; // "death knight"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer {55673}; // "enforcer"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm its_own {70845}; // " (its own)"
constexpr game::StrImm knight {55675}; // "knight"
constexpr game::StrImm muzzle_a_gun_gone_s_s {75225}; // "muzzle: a gun gone (%s %s)"
constexpr game::StrImm muzzle_s_g_shots_right_off {75235}; // "muzzle %s: %g shots, right off %.1f / other %.1f, left of..."
constexpr game::StrImm muzzle_s_skip_not_held_in {75232}; // "muzzle %s: SKIP (not held in both hands)"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm no_shooter {75226}; // "no shooter"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm s_two_s_s {75230}; // "%s, two %s%s"
constexpr game::StrImm vr_agrunt_grip_fit_nl {75231}; // "vr_agrunt_grip_fit\n"
constexpr game::StrImm vr_agrunt_shotdisarm {51401}; // "vr_agrunt_shotdisarm"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_muzzle_test.qc:27
float VR_AGMZ_Case (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMZ_Case);
	float ternary, ternary_77501, ternary_77502;
	bool t0;
	// vr_agmz_kind = (c >= 19) ? VR_AM_DKNIGHT : (c >= 17) ? VR_AM_KNIGHT : (c >= 10) ? VR_AM_ENFORCER : 0;
	if (c >= 19.0f)
	{
		ternary = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	else
	{
		if (c >= 17.0f)
		{
			ternary_77501 = G->VR_ATT_DAGGER_;
		}
		else
		{
			if (c >= 10.0f)
			{
				ternary_77502 = G->TRUE_;
			}
			else
			{
				ternary_77502 = 0.0f;
			}
			ternary_77501 = ternary_77502;
		}
		ternary = ternary_77501;
	}
	// (vr_agrunt_test_kind asked for a kind past the ones this test goes through: that one alone)
	G->vr_agmz_kind = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind) > 3.0f
	                      ? qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind)
	                      : ternary;
	// vr_agmz_native = ((c == 9) || (c == 10));
	G->vr_agmz_native = (c == 9.0f) || (c == 10.0f);
	// if(c == 0 || c == 11 || c == 18 || c == 20) { return WID_SHOTGUN; }
	t0 = (c == 0.0f) || (c == 11.0f);
	t0 = t0 || (c == 18.0f);
	if (t0 || (c == 20.0f))
	{
		return 4.0f;
	}
	// if(c == 1) { return WID_SUPER_SHOTGUN; }
	if (c == 1.0f)
	{
		return 5.0f;
	}
	// if(c == 2 || c == 12) { return WID_NAILGUN; }
	if ((c == 2.0f) || (c == 12.0f))
	{
		return 6.0f;
	}
	// if(c == 3 || c == 13) { return WID_SUPER_NAILGUN; }
	if ((c == 3.0f) || (c == 13.0f))
	{
		return 7.0f;
	}
	// if(c == 4 || c == 16 || c == 17 || c == 19) { return WID_NAILPISTOL; }
	t0 = (c == 4.0f) || (c == 16.0f);
	t0 = t0 || (c == 17.0f);
	if (t0 || (c == 19.0f))
	{
		return 29.0f;
	}
	// if(c == 5 || c == 14) { return WID_GRENADE_LAUNCHER; }
	if ((c == 5.0f) || (c == 14.0f))
	{
		return 8.0f;
	}
	// if(c == 6) { return WID_LIGHTNING; }
	if (c == 6.0f)
	{
		return 11.0f;
	}
	// if(c == 7 || c == 15) { return WID_ENFRIFLE; }
	if ((c == 7.0f) || (c == 15.0f))
	{
		return 16.0f;
	}
	// if(c == 8) { return WID_ADPLASMA; }
	if (c == 8.0f)
	{
		return 22.0f;
	}
	// if(c == 9) { return WID_GRUNTGUN; }
	if (c == 9.0f)
	{
		return 15.0f;
	}
	// return WID_ENFRIFLE; // (10: the enforcer's own)
	return 16.0f;
}

// vr_armedgrunt_muzzle_test.qc:45
glm::vec3 VR_AGMZ_Fire (Ent g_, Ent pr)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMZ_Fire);
	float before, t0, t1;
	int ternary, ternary_77502, e;
	glm::vec3 none;
	// if(!pr || !g)
	t1 = QCPP_ENOT (g_);
	if (QCPP_ENOT (pr) || t1)
	{
		// VR_AGT_Print(sprintf("muzzle: a gun gone (%s %s)", pr ? pr.netname : "none", g ? g.classname : "no shooter"));
		if (pr)
		{
			ternary = E (pr)->netname.id ();
		}
		else
		{
			ternary = qstr::none.id ();
		}
		if (g_)
		{
			ternary_77502 = E (g_)->classname.id ();
		}
		else
		{
			ternary_77502 = qstr::no_shooter.id ();
		}
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::muzzle_a_gun_gone_s_s, ternary, ternary_77502).bits ())));
		// return '0 0 -99999';
		return glm::vec3 (0.0f, 0.0f, -99999.0f);
	}
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// e.vr_agmz_seen = e.owner == g;
		t1 = QF (QCPP_ADDRESS (e, fld::vr_agmz_seen, 768058));
		QCPP_STOREP (QI (t1), QI (E (e)->owner.ofs () == g_.ofs ()));
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// entity oldself = self;
	// self = g;
	{
		const SelfScope selfScope (g_);
		// g.enemy = vr_agt_player;
		g_.set (&qfields::enemy, G->vr_agt_player);
		// if(pr.weaponinst)
		if (E (pr)->weaponinst)
		{
			// pr.weaponinst.wi_clip = max(pr.weaponinst.wi_clip, 8);
			t0 = E (pr)->weaponinst.bits ();
			F (OFS_RETURN) = qbi::max_ (E (E (pr)->weaponinst)->wi_clip, 8.0f);
			t1 = QF (QCPP_ADDRESS (QI (t0), fld::wi_clip, 768075));
			QCPP_STOREP (QI (t1), I (OFS_RETURN));
		}
		// pr.vr_ag_hk = 0;
		pr.set (&qfields::vr_ag_hk, 0.0f);
		// vector none = '0 0 -99999';
		none = glm::vec3 (0.0f, 0.0f, -99999.0f);
		// vr_tracer_from = none;
		G->vr_tracer_from = none;
		// g.muzzlepos = none;
		g_.set (&qfields::muzzlepos, none);
		// float before = pr.vr_ag_total_shots;
		before = E (pr)->vr_ag_total_shots;
		// VR_AG_ShootProp(pr);
		qc::VR_AG_ShootProp (pr);
		// self = oldself;
	}
	// if(pr.vr_ag_total_shots == before)
	if (E (pr)->vr_ag_total_shots == before)
	{
		// return none; // (held: its friend, its blast)
		return none;
	}
	// e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.owner == g && !e.vr_agmz_seen && vlen(e.velocity) > 200)
		t0 = E (e)->owner == g_;
		if (QI (t0))
		{
			t1 = !E (e)->vr_agmz_seen;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->velocity) > 200.0f;
		}
		if (t0 && t1)
		{
			// return e.origin; // (its projectile)
			return E (e)->origin;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// if(vr_tracer_from != none)
	if (qvne (G->vr_tracer_from, none))
	{
		// return vr_tracer_from; // (its pellets', its rounds')
		return G->vr_tracer_from;
	}
	// return g.muzzlepos; // (the beam's)
	return E (g_)->muzzlepos;
}

// vr_armedgrunt_muzzle_test.qc:99
float VR_AGMZ_Barrel (Ent pr, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMZ_Barrel);
	float ang;
	glm::vec3 fw, aim, turn, v0;
	// makevectors([-pr.angles_x, pr.angles_y, pr.angles_z]); // (a model's pitch is up)
	v0.x = 0.0f - E (pr)->angles.x;
	v0.y = E (pr)->angles.y;
	v0.z = E (pr)->angles.z;
	bi::makevectors (v0);
	// vector fw = v_forward;
	fw = G->v_forward;
	// vector aim = at - pr.origin;
	aim = at - E (pr)->origin;
	// vr_agmz_sv = VR_DegreesBetween(fw, aim);
	G->vr_agmz_sv = qc::VR_DegreesBetween (fw, aim);
	// vector turn = weapondrawnpose(pr, 0, 21);
	turn = bi::weapondrawnpose (pr, 0.0f, 21.0f);
	// float ang = vlen(turn);
	ang = qbi::vlen (turn);
	// vr_agmz_turn = ang;
	G->vr_agmz_turn = ang;
	// if(ang > 0.01)
	if (ang > 0.00999999978f)
	{
		// fw = VR_AG_Rotate(fw, turn * (1 / ang), ang);
		fw = qc::VR_AG_Rotate (fw, turn * (1.0f / ang), ang);
	}
	// return VR_DegreesBetween(fw, aim);
	return qc::VR_DegreesBetween (fw, aim);
}

// vr_armedgrunt_muzzle_test.qc:118
void VR_AGMZ_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMZ_Frame);
	float t2 = F (87733); // (read before written on a path: the VM's slot)
	float c, wid, bR, sR, aR, bL, sL, aL, moved, n, bad, offR, othR, offL, othL, k, dOwn, dOther, t0;
	int pl, g_, kn, ternary, ternary_77505, ternary_77506, name, ternary_77508, right, ternary_77510, left,
	    ternary_77512, e, nx, pr, ternary_77533, oth, ternary_77535, t1;
	glm::vec3 at, o, dir, mo, mp;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// pl.flags = pl.flags | FL_GODMODE;
	Ent (pl).set (&qfields::flags, (float)((int)E (pl)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// float c = vr_agt_index;
	c = G->vr_agt_index;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float wid = VR_AGMZ_Case(c);
	wid = qc::VR_AGMZ_Case (c);
	// string kn = vr_agmz_kind == VR_AM_DKNIGHT ? "death knight" : vr_agmz_kind == VR_AM_KNIGHT ? "knight"
	if (G->vr_agmz_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		ternary = qstr::death_knight.id ();
	}
	else
	{
		if (G->vr_agmz_kind == G->VR_ATT_DAGGER_)
		{
			ternary_77505 = qstr::knight.id ();
			// : vr_agmz_kind == VR_AM_ENFORCER ? "enforcer" : "grunt";
		}
		else
		{
			if (G->vr_agmz_kind == G->TRUE_)
			{
				ternary_77506 = qstr::enforcer.id ();
			}
			else
			{
				ternary_77506 = qstr::grunt.id ();
			}
			ternary_77505 = ternary_77506;
		}
		ternary = ternary_77505;
	}
	kn = ternary;
	// string name = sprintf("%s, two %s%s", kn, VR_AGT_Name(wid), vr_agmz_native ? " (its own)" : "");
	I (OFS_RETURN) = qc::VR_AGT_Name (wid).id ();
	t1 = QI (F (OFS_RETURN));
	if (G->vr_agmz_native != 0.0f)
	{
		ternary_77508 = qstr::its_own.id ();
	}
	else
	{
		ternary_77508 = qstr::empty.id ();
	}
	name = bi::sprintf (qstr::s_two_s_s, kn, t1, ternary_77508).id ();
	// if(c >= VR_AGMZ_N)
	if (c >= G->MGP_POISE_)
	{
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// cvar_set("vr_agrunt_test_kind", "0");
		bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n0);
		// pl.flags = pl.flags - (pl.flags & FL_GODMODE);
		t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (pl).set (&qfields::flags, t0);
		// cvar_set("vr_agrunt_shotdisarm", ftos(vr_agmz_keep_sd));
		bi::cvar_set (qstr::vr_agrunt_shotdisarm, Str (QI (bi::ftos (G->vr_agmz_keep_sd).bits ())));
		// localcmd("vr_agrunt_grip_fit\n"); // (every kind's hands drawn: the knights' grip fits, vr_aggrip.cpp gripFits)
		bi::localcmd (qstr::vr_agrunt_grip_fit_nl);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// return;
		return;
	}
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(c == 0)
		if (c == 0.0f)
		{
			// vr_agmz_keep_sd = cvar_hget(cvarh_vr_agrunt_shotdisarm);
			G->vr_agmz_keep_sd = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm);
			// cvar_set("vr_agrunt_shotdisarm", "0");
			bi::cvar_set (qstr::vr_agrunt_shotdisarm, qstr::n0);
		}
		// cvar_set("vr_agrunt_test_kind", ftos(vr_agmz_kind));
		bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_agmz_kind).bits ())));
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// vr_agt_grunt = VR_AGT_SpawnPair(wid, wid, 300);
		G->vr_agt_grunt = qc::VR_AGT_SpawnPair (wid, wid, 300.0f);
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// if(!g.vr_ag_prop || !g.vr_ag_prop2)
		t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
		if (!QI (t0))
		{
			t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop2));
		}
		if (t0 || QF (t1))
		{
			// VR_AGT_Print(sprintf("muzzle %s: SKIP (not held in both hands)", name));
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::muzzle_s_skip_not_held_in, name).bits ())));
			// VR_AGT_RemovePair(g);
			qc::VR_AGT_RemovePair (Ent (g_));
			// vr_agt_index = c + 1;
			G->vr_agt_index = c + 1.0f;
			// return;
			return;
		}
		// g.takedamage = DAMAGE_NO;
		Ent (g_).set (&qfields::takedamage, 0.0f);
		// g.enemy = pl;
		Ent (g_).set (&qfields::enemy, Ent (pl));
		// vr_agmz_frames = 0;
		G->vr_agmz_frames = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
	}
	// g.nextthink = time + 1; // (its AI held: it fires as told)
	t1 = QCPP_ADDRESS (g_, fld::nextthink, 768264);
	QCPP_STOREP (t1, QI (G->time + 1.0f));
	// vr_agmz_frames = vr_agmz_frames + 1;
	G->vr_agmz_frames = G->vr_agmz_frames + 1.0f;
	// if(vr_agmz_frames < 10)
	if (G->vr_agmz_frames < 10.0f)
	{
		// return; // (its arms drawn a few frames: the guns' drawn places known, weapondrawnpose 21 and 22)
		return;
	}
	// entity right = g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop2 : g.vr_ag_prop;
	if (E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f)
	{
		ternary_77510 = E (g_)->vr_ag_prop2.ofs ();
	}
	else
	{
		ternary_77510 = E (g_)->vr_ag_prop.ofs ();
	}
	right = ternary_77510;
	// entity left = g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop : g.vr_ag_prop2;
	if (E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f)
	{
		ternary_77512 = E (g_)->vr_ag_prop.ofs ();
	}
	else
	{
		ternary_77512 = E (g_)->vr_ag_prop2.ofs ();
	}
	left = ternary_77512;
	// vector at = VR_AI_Origin(pl);
	at = qc::VR_AI_Origin (game::self (), Ent (pl));
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// float bR = VR_AGMZ_Barrel(right, at);
		bR = qc::VR_AGMZ_Barrel (Ent (right), at);
		// float sR = vr_agmz_sv;
		sR = G->vr_agmz_sv;
		// float aR = vr_agmz_turn;
		aR = G->vr_agmz_turn;
		// float bL = VR_AGMZ_Barrel(left, at);
		bL = qc::VR_AGMZ_Barrel (Ent (left), at);
		// float sL = vr_agmz_sv;
		sL = G->vr_agmz_sv;
		// float aL = vr_agmz_turn;
		aL = G->vr_agmz_turn;
		// float moved = max(fabs(aR - vr_agmz_lastR), fabs(aL - vr_agmz_lastL));
		t0 = qbi::fabs (aR - G->vr_agmz_lastR);
		moved = qbi::max_ (t0, qbi::fabs (aL - G->vr_agmz_lastL));
		// vr_agmz_lastR = aR;
		G->vr_agmz_lastR = aR;
		// vr_agmz_lastL = aL;
		G->vr_agmz_lastL = aL;
		// if(vr_agmz_frames < vr_agmz_shot + 3 || (moved > 0.05 && vr_agmz_frames < vr_agmz_shot + 144))
		t0 = G->vr_agmz_frames < (G->vr_agmz_shot + 3.0f);
		if (!QI (t0))
		{
			t1 = QI (moved > 0.0500000007f);
			if (t1)
			{
				t2 = G->vr_agmz_frames < (G->vr_agmz_shot + 144.0f);
			}
			t1 = QI (QF (t1) && t2);
		}
		if (t0 || QF (t1))
		{
			// return;
			return;
		}
		// "(%.1f)", name, vr_agmz_frames - vr_agmz_shot, bR, sR, bL, sL));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::barrel_s_g_frames_after_its, name, G->vr_agmz_frames - G->vr_agmz_shot, bR, sR, bL, sL).bits ())));
		// "%.1f:", name, vr_agmz_restR, vr_agmz_restL, aR, aL),
		bi::sprintf (qstr::barrel_s_drawn_off_its_pose, name, G->vr_agmz_restR, G->vr_agmz_restL, aR, aL);
		// max(aR, vr_agmz_restR) <= VR_AGMZ_BARREL && max(aL, vr_agmz_restL) <= VR_AGMZ_BARREL);
		t0 = F (OFS_RETURN);
		t1 = QI (qbi::max_ (aR, G->vr_agmz_restR) <= G->IID_EMPATHY_SHIELDS_);
		if (t1)
		{
			t2 = qbi::max_ (aL, G->vr_agmz_restL) <= G->IID_EMPATHY_SHIELDS_;
		}
		t1 = QI (QF (t1) && t2);
		qc::VR_AGT_Check (Str (QI (t0)), QF (t1));
		// entity e = nextent(world);
		e = bi::nextent (G->world).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// entity nx = nextent(e);
			nx = bi::nextent (Ent (e)).ofs ();
			// if(e.owner == g && e != g.vr_ag_prop && e != g.vr_ag_prop2 && vlen(e.velocity) > 0)
			t0 = E (e)->owner.ofs () == g_;
			if (QI (t0))
			{
				t1 = QI (e != E (g_)->vr_ag_prop.ofs ());
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (e != E (g_)->vr_ag_prop2.ofs ());
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (qbi::vlen (E (e)->velocity) > 0.0f);
			}
			if (t0 && QF (t1))
			{
				// remove(e); // (its shots still flying: a grenade bursting by the next one)
				bi::remove (Ent (e));
			}
			// e = nx;
			e = nx;
		}
		// }
		// VR_AGT_RemovePair(g);
		qc::VR_AGT_RemovePair (Ent (g_));
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// vr_agt_index = c + 1;
		G->vr_agt_index = c + 1.0f;
		// vr_agt_step = 0;
		G->vr_agt_step = 0.0f;
		// return;
		return;
	}
	// if(vr_agmz_native)
	if (G->vr_agmz_native != 0.0f)
	{
		// right.vr_ag_native = 1;
		Ent (right).set (&qfields::vr_ag_native, 1.0f);
		// left.vr_ag_native = 1;
		Ent (left).set (&qfields::vr_ag_native, 1.0f);
	}
	// VR_AGMZ_Barrel(right, at);
	qc::VR_AGMZ_Barrel (Ent (right), at);
	// vr_agmz_restR = vr_agmz_turn;
	G->vr_agmz_restR = G->vr_agmz_turn;
	// VR_AGMZ_Barrel(left, at);
	qc::VR_AGMZ_Barrel (Ent (left), at);
	// vr_agmz_restL = vr_agmz_turn;
	G->vr_agmz_restL = G->vr_agmz_turn;
	// float n = 0;
	n = 0.0f;
	// float bad = 0;
	bad = 0.0f;
	// float offR = 0;
	offR = 0.0f;
	// float othR = 999;
	othR = 999.0f;
	// float offL = 0;
	offL = 0.0f;
	// float othL = 999;
	othL = 999.0f;
	// for(k = 0; k < 6; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 6.0f))
			break;
		// entity pr = (k & 1) ? left : right;
		if ((float)((int)k & (int)1.0f) != 0.0f)
		{
			ternary_77533 = left;
		}
		else
		{
			ternary_77533 = right;
		}
		pr = ternary_77533;
		// entity oth = (k & 1) ? right : left;
		if ((float)((int)k & (int)1.0f) != 0.0f)
		{
			ternary_77535 = right;
		}
		else
		{
			ternary_77535 = left;
		}
		oth = ternary_77535;
		// vector o = VR_AGMZ_Fire(g, pr);
		o = qc::VR_AGMZ_Fire (Ent (g_), Ent (pr));
		// if(o == '0 0 -99999')
		if (qveq (o, glm::vec3 (0.0f, 0.0f, -99999.0f)))
		{
			// continue;
			// vector dir = normalize(VR_AI_Origin(pl) - pr.origin);
		}
		else
		{
			QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (pl)));
			dir = qbi::normalize (QV (OFS_RETURN) - E (pr)->origin);
			// vector mo = VR_AG_DrawnMuzzle(oth, dir); // (each where it is: this one as it fired, the other as it was)
			mo = qc::VR_AG_DrawnMuzzle (Ent (oth), dir);
			// vector mp = VR_AG_DrawnMuzzle(pr, dir);
			mp = qc::VR_AG_DrawnMuzzle (Ent (pr), dir);
			// float dOwn = vlen(o - mp);
			dOwn = qbi::vlen (o - mp);
			// float dOther = vlen(o - mo);
			dOther = qbi::vlen (o - mo);
			// n = n + 1;
			n = n + 1.0f;
			// if(dOwn > 14 || dOwn >= dOther) // (a shot from behind what its muzzle is in: VR_ShotPlace, along its own gun)
			if ((dOwn > 14.0f) || (dOwn >= dOther))
			{
				// bad = bad + 1;
				bad = bad + 1.0f;
			}
			// if(k & 1)
			if ((float)((int)k & (int)1.0f) != 0.0f)
			{
				// offL = max(offL, dOwn);
				offL = qbi::max_ (offL, dOwn);
				// othL = min(othL, dOther);
				othL = qbi::min_ (othL, dOther);
				// else
				// offR = max(offR, dOwn);
			}
			else
			{
				offR = qbi::max_ (offR, dOwn);
				// othR = min(othR, dOther);
				othR = qbi::min_ (othR, dOther);
				// }
			}
		}
		k = k + 1.0f;
	}
	// offR, othR, offL, othL), n >= 4 && bad == 0);
	bi::sprintf (qstr::muzzle_s_g_shots_right_off, name, n, offR, othR, offL, othL);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((n >= 4.0f) && (bad == 0.0f)));
	// vr_agmz_shot = vr_agmz_frames;
	G->vr_agmz_shot = G->vr_agmz_frames;
	// vr_agmz_lastR = -99;
	G->vr_agmz_lastR = -99.0f;
	// vr_agmz_lastL = -99;
	G->vr_agmz_lastL = -99.0f;
	// vr_agt_step = 2;
	G->vr_agt_step = 2.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGMZ_Case ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGMZ_Case (F (OFS_PARM0));
}
void VR_AGMZ_Fire ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGMZ_Fire (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QSETV (OFS_RETURN, r);
}
void VR_AGMZ_Barrel ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGMZ_Barrel (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_AGMZ_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGMZ_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
