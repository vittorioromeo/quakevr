// vr_armedgrunt_second_test.cpp -- the game code of QuakeC's vr_armedgrunt_second_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_second_test.h"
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
constexpr int VR_AGSN_Dist = 21182;
constexpr int VR_AGSN_Combat = 21183;
constexpr int VR_AGSN_Frame = 21184;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cleared {58773}; // "cleared"
constexpr game::StrImm empty {57035}; // "empty"
constexpr game::StrImm full {57036}; // "full"
constexpr game::StrImm idle {56055}; // "idle"
constexpr game::StrImm idle_far {73696}; // "idle, far"
constexpr game::StrImm in_a_fight {73699}; // "in a fight"
constexpr game::StrImm in_a_fight_past_the_combat {73697}; // "in a fight, past the combat range"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm no {58129}; // "no"
constexpr game::StrImm second_4_never_set_out {73694}; // "second 4: never set out"
constexpr game::StrImm second_4_weapon_taken_away_on {73701}; // "second 4: weapon taken away on the way: gave up (pickups ..."
constexpr game::StrImm second_g_0f_away_not_taken {73700}; // "second %g: %.0f away: not taken in time"
constexpr game::StrImm second_g_s_0f_away_took {73698}; // "second %g: %s, %.0f away: took it up, the trip (downtime,..."
constexpr game::StrImm second_g_s_weapon_0f_away {73695}; // "second %g: %s weapon %.0f away left: set out %s, pickups ..."
constexpr game::StrImm still_set {73702}; // "still set"
constexpr game::StrImm taken {57365}; // "taken"
constexpr game::StrImm test_211_over {73693}; // "test 211 over:"
constexpr game::StrImm vr_agrunt_dual_pickup {51271}; // "vr_agrunt_dual_pickup"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm yes {58128}; // "yes"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_second_test.qc:20
float VR_AGSN_Dist (float c)
{
	const FnFrame frame (fnum::VR_AGSN_Dist);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	// float(float c) VR_AGSN_Dist = { return c == 0 ? 120 : c == 1 ? 300 : c == 2 ? 110 : c == 3 ? 52 : 140; };
	if (c == 0.0f)
	{
		ternary = 120.0f;
		return ternary;
	}
	if (c == 1.0f)
	{
		ternary_77501 = 300.0f;
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77502 = 110.0f;
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77503 = 52.0f;
			}
			else
			{
				ternary_77503 = 140.0f;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_second_test.qc:21
float VR_AGSN_Combat (float c)
{
	const FnFrame frame (fnum::VR_AGSN_Combat);
	// float(float c) VR_AGSN_Combat = { return c == 2 || c == 3; };
	return (c == 2.0f) || (c == 3.0f);
}

// vr_armedgrunt_second_test.qc:24
void VR_AGSN_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGSN_Frame);
	float t2 = F (77521); // (read before written on a path: the VM's slot)
	float c, trip, t0;
	int p, src, g_, ternary, ternary_77510, ternary_77511, ternary_77513, ternary_77514, ternary_77515, t1;
	glm::vec3 at, spot, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// float c = vr_agsn_case;
	c = G->vr_agsn_case;
	// p.flags = p.flags | FL_GODMODE;
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(c >= 5)
		if (c >= 5.0f)
		{
			// cvar_set("vr_agrunt_dual_pickup", ftos(vr_agsn_keep_pickup));
			bi::cvar_set (qstr::vr_agrunt_dual_pickup, Str (QI (bi::ftos (G->vr_agsn_keep_pickup).bits ())));
			// p.flags = p.flags - (p.flags & (FL_GODMODE | FL_NOTARGET));
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)192.0f);
			Ent (p).set (&qfields::flags, t0);
			// VR_Test_VerdictPart("test 211 over:");
			qc::VR_Test_VerdictPart (qstr::test_211_over);
			// vr_agsn_case = 0;
			G->vr_agsn_case = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// if(c == 0)
		if (c == 0.0f)
		{
			// vr_agsn_keep_pickup = cvar_hget(cvarh_vr_agrunt_dual_pickup);
			G->vr_agsn_keep_pickup = qbi::cvar_hget (G->cvarh_vr_agrunt_dual_pickup);
			// cvar_set("vr_agrunt_dual_pickup", "1");
			bi::cvar_set (qstr::vr_agrunt_dual_pickup, qstr::n1);
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// if(VR_AGSN_Combat(c)) { p.flags = p.flags - (p.flags & FL_NOTARGET); }
		t0 = qc::VR_AGSN_Combat (c) != 0.0f;
		if (QI (t0))
		{
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// else { p.flags = p.flags | FL_NOTARGET; }
		}
		else
		{
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
			// vr_agsn_g = VR_AGT_Spawn(WID_SHOTGUN, 260);
		}
		G->vr_agsn_g = qc::VR_AGT_Spawn (4.0f, 260.0f);
		// entity src = VR_AGT_Spawn(WID_NAILGUN, 220);
		src = qc::VR_AGT_Spawn (6.0f, 220.0f).ofs ();
		// vector at = src.origin;
		at = E (src)->origin;
		// VR_AG_DropHeld(src, '0 0 0');
		qc::VR_AG_DropHeld (Ent (src), glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_AGT_Remove(src);
		qc::VR_AGT_Remove (Ent (src));
		// vr_agsn_w = VR_AGT_LyingNear(at);
		G->vr_agsn_w = qc::VR_AGT_LyingNear (at);
		// makevectors(vr_agsn_g.angles);
		bi::makevectors (E (G->vr_agsn_g)->angles);
		// vector spot = vr_agsn_g.origin + v_right * VR_AGSN_Dist(c);
		v0 = E (G->vr_agsn_g)->origin;
		F (OFS_RETURN) = qc::VR_AGSN_Dist (c);
		spot = v0 + (G->v_right * F (OFS_RETURN));
		// traceline(spot, spot - '0 0 64', TRUE, vr_agsn_w);
		bi::traceline (spot, spot - glm::vec3 (0.0f, 0.0f, 64.0f), G->TRUE_, G->vr_agsn_w);
		// setorigin(vr_agsn_w, trace_endpos + '0 0 2');
		bi::setorigin (G->vr_agsn_w, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 2.0f));
		// vr_agsn_w.velocity = '0 0 0';
		G->vr_agsn_w.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agsn_home = vr_agsn_g.origin;
		G->vr_agsn_home = E (G->vr_agsn_g)->origin;
		// vr_agsn_t0 = 0;
		G->vr_agsn_t0 = 0.0f;
		// vr_agsn_t1 = 0;
		G->vr_agsn_t1 = 0.0f;
		// vr_agsn_gave = 0;
		G->vr_agsn_gave = 0.0f;
		// if(VR_AGSN_Combat(c))
		t0 = qc::VR_AGSN_Combat (c) != 0.0f;
		if (QI (t0))
		{
			// VR_AGT_Hunt(vr_agsn_g); // (at once: before it can look for a weapon as an idle one)
			qc::VR_AGT_Hunt (G->vr_agsn_g);
		}
		// vr_agt_until = time + 8; // (a take's safety net; the others' window)
		G->vr_agt_until = G->time + 8.0f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// entity g = vr_agsn_g;
	g_ = G->vr_agsn_g.ofs ();
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(g.vr_ag_seek && !vr_agsn_t0)
		t1 = QI (!G->vr_agsn_t0);
		if (E (g_)->vr_ag_seek.bits () && QF (t1))
		{
			// vr_agsn_t0 = time;
			G->vr_agsn_t0 = G->time;
			// if(c == 4)
			if (c == 4.0f)
			{
				// vr_agsn_gave = TRUE;
				G->vr_agsn_gave = G->TRUE_;
				// vr_agsn_w.weaponinst = world;
				G->vr_agsn_w.set (&qfields::weaponinst, G->world);
				// vr_agsn_w.classname = "taken"; // (a freed entity keeps its classname: what a pick-up by another does)
				G->vr_agsn_w.set (&qfields::classname, qstr::taken);
				// remove(vr_agsn_w); // (taken away by someone else)
				bi::remove (G->vr_agsn_w);
			}
			// if(c == 4)
		}
		if (c == 4.0f)
		{
			// if(vr_agsn_gave && !g.vr_ag_seek && time > vr_agsn_t0 + 0.2)
			t0 = G->vr_agsn_gave != 0.0f;
			if (QI (t0))
			{
				t0 = QCPP_ENOT (E (g_)->vr_ag_seek);
			}
			t0 = G->vr_agsn_gave && t0;
			if (QI (t0))
			{
				t1 = QI (G->time > (G->vr_agsn_t0 + 0.200000003f));
			}
			if (t0 && QF (t1))
			{
				// vr_agt_until = time + 3; // (nothing else to go for: watched a while)
				G->vr_agt_until = G->time + 3.0f;
				// vr_agt_step = 3;
				G->vr_agt_step = 3.0f;
				// return;
				return;
			}
			// else if(time >= vr_agt_until)
			if (G->time >= G->vr_agt_until)
			{
				// VR_AGT_Check("second 4: never set out", FALSE);
				qc::VR_AGT_Check (qstr::second_4_never_set_out, G->cVR_OffHand);
				// vr_agsn_case = c + 1;
				G->vr_agsn_case = c + 1.0f;
				// vr_agt_step = 0;
				G->vr_agt_step = 0.0f;
			}
			// return;
			return;
		}
		// if(c == 1 || c == 2)
		t1 = QI (c == 2.0f);
		if ((c == 1.0f) || QF (t1))
		{
			// if(c == 2)
			if (c == 2.0f)
			{
				// setorigin(g, vr_agsn_home); // (a hunter walks about and would pass the weapon: held where it stands, fire only)
				bi::setorigin (Ent (g_), G->vr_agsn_home);
				// g.velocity = '0 0 0';
				Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			}
			// if(time >= vr_agt_until - 3) // (5 s: ten looks of its 0.5 s)
			if (G->time >= (G->vr_agt_until - 3.0f))
			{
				// c == 1 ? "idle, far" : "in a fight, past the combat range", VR_AGSN_Dist(c), vr_agsn_t0 ? "yes" : "no",
				if (c == 1.0f)
				{
					ternary = qstr::idle_far.id ();
				}
				else
				{
					ternary = qstr::in_a_fight_past_the_combat.id ();
				}
				F (OFS_RETURN) = qc::VR_AGSN_Dist (c);
				t1 = QI (F (OFS_RETURN));
				if (G->vr_agsn_t0 != 0.0f)
				{
					ternary_77510 = qstr::yes.id ();
				}
				else
				{
					ternary_77510 = qstr::no.id ();
					// g.vr_ag_pickups, g.vr_ag_prop2 ? "full" : "empty"), !vr_agsn_t0 && g.vr_ag_pickups == 0 && !g.vr_ag_prop2);
				}
				if (E (g_)->vr_ag_prop2)
				{
					ternary_77511 = qstr::full.id ();
				}
				else
				{
					ternary_77511 = qstr::empty.id ();
				}
				bi::sprintf (qstr::second_g_s_weapon_0f_away, c, ternary, t1, ternary_77510, E (g_)->vr_ag_pickups, ternary_77511);
				t0 = !G->vr_agsn_t0;
				t1 = QI (F (OFS_RETURN));
				if (QI (t0))
				{
					t2 = E (g_)->vr_ag_pickups == 0.0f;
				}
				t0 = t0 && t2;
				if (QI (t0))
				{
					t2 = QCPP_ENOT (E (g_)->vr_ag_prop2);
				}
				qc::VR_AGT_Check (Str (t1), float (t0 && t2));
				// VR_AGT_Remove(g);
				qc::VR_AGT_Remove (Ent (g_));
				// vr_agsn_case = c + 1;
				G->vr_agsn_case = c + 1.0f;
				// vr_agt_step = 0;
				G->vr_agt_step = 0.0f;
			}
			// return;
			return;
		}
		// if(g.vr_ag_prop2 && g.vr_ag_took_at <= 0)
		t0 = E (g_)->vr_ag_prop2.bits ();
		if (QI (t0))
		{
			t1 = QI (E (g_)->vr_ag_took_at <= 0.0f);
		}
		if (t0 && QF (t1))
		{
			// vr_agsn_t1 = time;
			G->vr_agsn_t1 = G->time;
			// float trip = vr_agsn_t1 - vr_agsn_t0;
			trip = G->vr_agsn_t1 - G->vr_agsn_t0;
			// c, c == 0 ? "idle" : "in a fight", VR_AGSN_Dist(c), trip, g.vr_ag_prop2.netname),
			if (c == 0.0f)
			{
				ternary_77513 = qstr::idle.id ();
			}
			else
			{
				ternary_77513 = qstr::in_a_fight.id ();
			}
			F (OFS_RETURN) = qc::VR_AGSN_Dist (c);
			bi::sprintf (qstr::second_g_s_0f_away_took,
			             c,
			             ternary_77513,
			             F (OFS_RETURN),
			             trip,
			             E (E (g_)->vr_ag_prop2)->netname.bits ());
			// g.vr_ag_pickups == 1 && (c == 0 || trip < cvar_hget(cvarh_vr_agrunt_second_combat_time) + VR_AG_SECOND_TAKE + 0.5));
			t0 = E (g_)->vr_ag_pickups == 1.0f;
			t1 = QI (F (OFS_RETURN));
			if (QI (t0))
			{
				t2 = c == 0.0f ||
				     trip < ((qbi::cvar_hget (G->cvarh_vr_agrunt_second_combat_time) + G->VR_MELEE_GUN_BUTT_) + 0.5f);
			}
			qc::VR_AGT_Check (Str (t1), float (t0 && t2));
			// VR_AGT_Remove(g);
			qc::VR_AGT_Remove (Ent (g_));
			// vr_agsn_case = c + 1;
			G->vr_agsn_case = c + 1.0f;
			// vr_agt_step = 0;
			G->vr_agt_step = 0.0f;
			// return;
			return;
		}
		// else if(time >= vr_agt_until)
		if (G->time >= G->vr_agt_until)
		{
			// VR_AGT_Check(sprintf("second %g: %.0f away: not taken in time", c, VR_AGSN_Dist(c)), FALSE);
			F (OFS_RETURN) = qc::VR_AGSN_Dist (c);
			F (OFS_PARM0) = bi::sprintf (qstr::second_g_0f_away_not_taken, c, F (OFS_RETURN)).bits ();
			F (OFS_PARM1) = G->cVR_OffHand;
			QCPP_CALL (737178, 2, qct::VR_AGT_Check);
			// VR_AGT_Remove(g);
			qc::VR_AGT_Remove (Ent (g_));
			// vr_agsn_case = c + 1;
			G->vr_agsn_case = c + 1.0f;
			// vr_agt_step = 0;
			G->vr_agt_step = 0.0f;
		}
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// g.vr_ag_prop2 ? "full" : "empty", g.vr_ag_seek ? "still set" : "cleared"),
		if (E (g_)->vr_ag_prop2)
		{
			ternary_77514 = qstr::full.id ();
		}
		else
		{
			ternary_77514 = qstr::empty.id ();
		}
		if (E (g_)->vr_ag_seek)
		{
			ternary_77515 = qstr::still_set.id ();
		}
		else
		{
			ternary_77515 = qstr::cleared.id ();
		}
		bi::sprintf (qstr::second_4_weapon_taken_away_on, E (g_)->vr_ag_pickups, ternary_77514, ternary_77515);
		// g.vr_ag_pickups == 0 && !g.vr_ag_prop2 && !g.vr_ag_seek);
		t0 = E (g_)->vr_ag_pickups == 0.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = QCPP_ENOT (E (g_)->vr_ag_prop2);
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = QCPP_ENOT (E (g_)->vr_ag_seek);
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// vr_agsn_case = c + 1;
		G->vr_agsn_case = c + 1.0f;
		// vr_agt_step = 0;
		G->vr_agt_step = 0.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGSN_Dist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGSN_Dist (F (OFS_PARM0));
}
void VR_AGSN_Combat ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGSN_Combat (F (OFS_PARM0));
}
void VR_AGSN_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGSN_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
