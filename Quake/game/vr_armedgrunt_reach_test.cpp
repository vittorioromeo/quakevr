// vr_armedgrunt_reach_test.cpp -- the game code of QuakeC's vr_armedgrunt_reach_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_reach_test.h"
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
constexpr int angles_y = 20;
constexpr int velocity = 16;
constexpr int v_angle_y = 71;
constexpr int velocity_y = 17;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGMR_Wid = 21611;
constexpr int VR_AGMR_Flags = 21612;
constexpr int VR_AGMR_Name = 21613;
constexpr int VR_AGMR_Kind = 21614;
constexpr int VR_AGMR_Dist = 21615;
constexpr int VR_AGMR_Spawn = 21616;
constexpr int VR_AGMR_PlaceYou = 21617;
constexpr int VR_AGMR_Watch = 21618;
constexpr int VR_AGMR_Frame = 21619;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm axe {59883}; // "axe"
constexpr game::StrImm backed_off_it_attacked_again_after {75257}; // "backed off: it attacked again after %.2f s from %.1f; %s:..."
constexpr game::StrImm chainsaw {55232}; // "chainsaw"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fists {55237}; // "fists"
constexpr game::StrImm long_sword {75249}; // "long sword"
constexpr game::StrImm melee_reach_an_attack_missed_phase {75251}; // "melee reach: an attack missed (phase %g, began %.0f, %.0f..."
constexpr game::StrImm melee_reach_phase_g_timed_out {75253}; // "melee reach: phase %g timed out (%g attacks, %.0f apart)"
constexpr game::StrImm melee_reach_s_s_standoff_0f {75256}; // "melee reach: %s %s: standoff %.0f, stood %.1f as its blow..."
constexpr game::StrImm melee_reach_trial_g_s_with {75252}; // "melee reach: trial %g: %s with %s: its weapon %.1f long f..."
constexpr game::StrImm mjolnir {57741}; // "mjolnir"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm no_standoff {75255}; // "no standoff"
constexpr game::StrImm stepped_in_to_0f_it_struck {75254}; // "stepped in to %.0f, it struck from %.1f"
constexpr game::StrImm sword {59838}; // "sword"
constexpr game::StrImm the_line_met_s_at_2f {75250}; // "the line met %s at %.2f; parries %g"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_reach_test.qc:40
float VR_AGMR_Wid (float w)
{
	const FnFrame frame (fnum::VR_AGMR_Wid);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	// return w == 0 ? -1 : w == 1 ? WID_AXE : (w == 2 || w == 3) ? WID_SWORD : w == 4 ? WID_MJOLNIR : WID_CHAINSAW;
	if (w == 0.0f)
	{
		ternary = -1.0f;
		return ternary;
	}
	if (w == 1.0f)
	{
		ternary_77501 = 2.0f;
	}
	else
	{
		if ((w == 2.0f) || (w == 3.0f))
		{
			ternary_77502 = 13.0f;
		}
		else
		{
			if (w == 4.0f)
			{
				ternary_77503 = 3.0f;
			}
			else
			{
				ternary_77503 = 14.0f;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_reach_test.qc:43
float VR_AGMR_Flags (float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMR_Flags);
	float ternary;
	// float(float w) VR_AGMR_Flags = { return w == 3 ? QVR_WPNFLAG_USE_SECONDARY_AMMO : 0; }; // (the hell knight's sword)
	if (w == 3.0f)
	{
		ternary = G->TRUE_;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_armedgrunt_reach_test.qc:45
Str VR_AGMR_Name (float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMR_Name);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// return w == 0 ? "fists" : w == 1 ? "axe" : w == 2 ? "sword" : w == 3 ? "long sword" : w == 4 ? "mjolnir" : "chainsaw";
	if (w == 0.0f)
	{
		ternary = qstr::fists.id ();
		return Str (ternary);
	}
	if (w == 1.0f)
	{
		ternary_77501 = qstr::axe.id ();
	}
	else
	{
		if (w == 2.0f)
		{
			ternary_77502 = qstr::sword.id ();
		}
		else
		{
			if (w == 3.0f)
			{
				ternary_77503 = qstr::long_sword.id ();
			}
			else
			{
				if (w == 4.0f)
				{
					ternary_77504 = qstr::mjolnir.id ();
				}
				else
				{
					ternary_77504 = qstr::chainsaw.id ();
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_reach_test.qc:48
Str VR_AGMR_Kind (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMR_Kind);
	// string(float k) VR_AGMR_Kind = { VR_AM_Row(k); return vr_am_name; };
	qc::VR_AM_Row (k);
	return G->vr_am_name;
}

// vr_armedgrunt_reach_test.qc:52
float VR_AGMR_Dist (Ent a, Ent b)
{
	const FnFrame frame (fnum::VR_AGMR_Dist);
	glm::vec3 to;
	// vector to = a.origin - b.origin;
	to = E (a)->origin - E (b)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// return vlen(to);
	return qbi::vlen (to);
}

// vr_armedgrunt_reach_test.qc:60
Ent VR_AGMR_Spawn (float k, float wid, float flags, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMR_Spawn);
	int p, oldself, g_;
	glm::vec3 at;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors([0, vr_agmr_yaw, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->vr_agmr_yaw);
	// vector at = p.origin + v_forward * dist;
	at = E (p)->origin + (G->v_forward * dist);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 768909, F (OFS_RETURN));
	// self.weapon = wid;
	game::self ().set (&qfields::weapon, wid);
	// self.weaponflags = flags;
	game::self ().set (&qfields::weaponflags, flags);
	// VR_AM_Spawn(k);
	qc::VR_AM_Spawn (k);
	// entity g = self;
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return Ent (g_);
}

// vr_armedgrunt_reach_test.qc:78
void VR_AGMR_PlaceYou (Ent pl, Ent g_, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMR_PlaceYou);
	glm::vec3 to, at, v0, v1;
	// vector to = pl.origin - g.origin;
	to = E (pl)->origin - E (g_)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// vector at = g.origin + normalize(to) * d;
	v0 = E (g_)->origin;
	v1 = qbi::normalize (to) * d;
	at = v0 + v1;
	// at_z = pl.origin_z;
	at.z = E (pl)->origin.z;
	// setorigin(pl, at);
	bi::setorigin (pl, at);
	// pl.velocity = '0 0 0';
	pl.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// vr_armedgrunt_reach_test.qc:89
void VR_AGMR_Watch (Ent pl, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMR_Watch);
	float t1 = F (87732); // (read before written on a path: the VM's slot)
	float d, on, hit, t0;
	int met;
	glm::vec3 dir, v0;
	// float d = VR_AGMR_Dist(g, pl);
	d = qc::VR_AGMR_Dist (g_, pl);
	// if(g.vr_ag_strikes != vr_agmr_strikes)
	if (E (g_)->vr_ag_strikes != G->vr_agmr_strikes)
	{
		// vr_agmr_strikes = g.vr_ag_strikes;
		G->vr_agmr_strikes = E (g_)->vr_ag_strikes;
		// if(vr_agmr_actat && !vr_agmr_struck && vr_agmr_actph == vr_agmr_phase)
		t1 = G->vr_agmr_actph == G->vr_agmr_phase;
		if ((G->vr_agmr_actat && (!G->vr_agmr_struck)) && t1)
		{
			// vr_agmr_struck = 1;
			G->vr_agmr_struck = 1.0f;
			// if(vr_agmr_phase == 1) { vr_agmr_dsum = vr_agmr_dsum + d; vr_agmr_dn = vr_agmr_dn + 1; }
			if (G->vr_agmr_phase == 1.0f)
			{
				G->vr_agmr_dsum = G->vr_agmr_dsum + d;
				G->vr_agmr_dn = G->vr_agmr_dn + 1.0f;
				// else if(vr_agmr_phase == 2) { vr_agmr_dB = d; }
			}
			else if (G->vr_agmr_phase == 2.0f)
			{
				G->vr_agmr_dB = d;
				// else { vr_agmr_dC = d; }
			}
			else
			{
				G->vr_agmr_dC = d;
				// float on = g.vr_ag_act != 0 && g.vr_ag_act != VR_AGP_SHOVE && g.vr_ag_act != VR_AGP_CAST;
			}
		}
	}
	t0 = E (g_)->vr_ag_act != 0.0f;
	if (QI (t0))
	{
		t1 = E (g_)->vr_ag_act != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	on = (t0 && t1) && E (g_)->vr_ag_act != G->AID_LAVA_NAILS_;
	// if(vr_agmr_actat && (!on || g.vr_ag_act_at != vr_agmr_actat) && vr_agmr_actph != vr_agmr_phase)
	t0 = G->vr_agmr_actat != 0.0f;
	if (QI (t0))
	{
		t0 = !on || E (g_)->vr_ag_act_at != G->vr_agmr_actat;
	}
	t1 = G->vr_agmr_actph != G->vr_agmr_phase;
	if ((G->vr_agmr_actat && t0) && t1)
	{
		// vr_agmr_actat = 0; // (begun before you moved: not the phase's)
		G->vr_agmr_actat = 0.0f;
	}
	// if(vr_agmr_actat && (!on || g.vr_ag_act_at != vr_agmr_actat))
	t0 = G->vr_agmr_actat != 0.0f;
	if (QI (t0))
	{
		t0 = !on || E (g_)->vr_ag_act_at != G->vr_agmr_actat;
	}
	if (G->vr_agmr_actat && t0)
	{
		// float hit = vr_ag_player_dmg > vr_agmr_dmg0;
		hit = G->vr_ag_player_dmg > G->vr_agmr_dmg0;
		// vr_agmr_hits = vr_agmr_hits + hit;
		G->vr_agmr_hits = G->vr_agmr_hits + hit;
		// vr_agmr_all = vr_agmr_all + 1;
		G->vr_agmr_all = G->vr_agmr_all + 1.0f;
		// vr_agmr_n = vr_agmr_n + 1;
		G->vr_agmr_n = G->vr_agmr_n + 1.0f;
		// if(!hit)
		if (!QI (hit))
		{
			// vector dir = normalize(g.handvel);
			dir = qbi::normalize (E (g_)->handvel);
			// traceline(g.handpos - dir * 6, g.handpos + dir * 85, MOVE_HITMODEL_MELEE, g);
			v0 = E (g_)->handpos - (dir * 6.0f);
			bi::traceline (v0, E (g_)->handpos + (dir * 85.0f), G->MOVE_HITMODEL_MELEE_, g_);
			// vr_drp_parries);
			met = bi::sprintf (qstr::the_line_met_s_at_2f, E (G->trace_ent)->classname.bits (), G->trace_fraction, G->vr_drp_parries)
			          .id ();
			// "its tip %v, its way %v: %s)", vr_agmr_phase, vr_agmr_d0, d, g.handpos - pl.origin,
			v0 = E (g_)->handpos - E (pl)->origin;
			// g.muzzlepos - pl.origin, dir, met));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::melee_reach_an_attack_missed_phase,
			                 G->vr_agmr_phase,
			                 G->vr_agmr_d0,
			                 d,
			                 v0,
			                 E (g_)->muzzlepos - E (pl)->origin,
			                 dir,
			                 met)
			        .bits ())));
		}
		// vr_agmr_actat = 0;
		G->vr_agmr_actat = 0.0f;
	}
	// if(on && !vr_agmr_actat)
	if (on && (!G->vr_agmr_actat))
	{
		// vr_agmr_actat = g.vr_ag_act_at;
		G->vr_agmr_actat = E (g_)->vr_ag_act_at;
		// vr_agmr_actph = vr_agmr_phase;
		G->vr_agmr_actph = G->vr_agmr_phase;
		// vr_agmr_dmg0 = vr_ag_player_dmg;
		G->vr_agmr_dmg0 = G->vr_ag_player_dmg;
		// vr_agmr_struck = 0;
		G->vr_agmr_struck = 0.0f;
		// vr_agmr_d0 = d;
		G->vr_agmr_d0 = d;
		// if(vr_agmr_phase == 2 && vr_agmr_tB < 0)
		if ((G->vr_agmr_phase == 2.0f) && (G->vr_agmr_tB < 0.0f))
		{
			// vr_agmr_tB = time - vr_agmr_at;
			G->vr_agmr_tB = G->time - G->vr_agmr_at;
		}
		// };
	}
}

// vr_armedgrunt_reach_test.qc:143
void VR_AGMR_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMR_Frame);
	float k, w, done, t, dA, ternary, standOk, heldOk, ok, t0, t1;
	int pl, g_, ternary_77508, inC, ternary_77512, what;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agmr_trial == 0 && vr_agmr_phase == 0 && !vr_agmr_yaw)
	t0 = (G->vr_agmr_trial == 0.0f) && (G->vr_agmr_phase == 0.0f);
	t1 = !G->vr_agmr_yaw;
	if (t0 && t1)
	{
		// vr_agmr_home = pl.origin;
		G->vr_agmr_home = E (pl)->origin;
		// vr_agmr_yaw = pl.angles_y + 0.001;
		G->vr_agmr_yaw = E (pl)->angles.y + 0.00100000005f;
	}
	// if(vr_agmr_trial >= VR_AGMR_N)
	t0 = G->vr_agmr_trial >= G->IID_NAILS_;
	if (QI (t0))
	{
		// if(g && g.classname != "") { VR_AGT_Remove(g); }
		if (g_)
		{
			t0 = QCPP_SNE (E (g_)->classname, qstr::empty);
		}
		if (QF (g_) && t0)
		{
			qc::VR_AGT_Remove (Ent (g_));
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// vr_agmr_trial = 0;
		G->vr_agmr_trial = 0.0f;
		// vr_agmr_yaw = 0;
		G->vr_agmr_yaw = 0.0f;
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// return;
		return;
	}
	// float k = floor(vr_agmr_trial / VR_AGMR_WEAPONS);
	k = qbi::floor (G->vr_agmr_trial / G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// float w = vr_agmr_trial - k * VR_AGMR_WEAPONS;
	w = G->vr_agmr_trial - (k * G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// if(vr_agmr_phase == 0)
	t0 = G->vr_agmr_phase == 0.0f;
	if (QI (t0))
	{
		// if(g && g.classname != "" && g.health > 0) { VR_AGT_Remove(g); }
		if (g_)
		{
			t0 = QCPP_SNE (E (g_)->classname, qstr::empty);
		}
		t0 = QF (g_) && t0;
		if (QI (t0))
		{
			t1 = E (g_)->health > 0.0f;
		}
		if (t0 && t1)
		{
			qc::VR_AGT_Remove (Ent (g_));
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// VR_AGPT_EmptyHand(pl);
		qc::VR_AGPT_EmptyHand (Ent (pl));
		// pl.angles_y = vr_agmr_yaw;
		QSETF (pl, fld::angles_y, 769098, G->vr_agmr_yaw);
		// pl.v_angle_y = vr_agmr_yaw;
		QSETF (pl, fld::v_angle_y, 769100, G->vr_agmr_yaw);
		// pl.fixangle = TRUE;
		Ent (pl).set (&qfields::fixangle, G->TRUE_);
		// setorigin(pl, vr_agmr_home);
		bi::setorigin (Ent (pl), G->vr_agmr_home);
		// pl.velocity = '0 0 0';
		Ent (pl).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agt_grunt = VR_AGMR_Spawn(k, VR_AGMR_Wid(w), VR_AGMR_Flags(w), 160);
		t0 = qc::VR_AGMR_Wid (w);
		G->vr_agt_grunt = qc::VR_AGMR_Spawn (k, t0, qc::VR_AGMR_Flags (w), 160.0f);
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_agmr_s = VR_AG_MeleeStandoff(g);
		G->vr_agmr_s = qc::VR_AG_MeleeStandoff (Ent (g_));
		// "standoff %.1f (raw %.1f)", vr_agmr_trial, VR_AGMR_Kind(k), VR_AGMR_Name(w), vr_ag_msp_len,
		t0 = qc::VR_AGMR_Kind (k).bits ();
		I (OFS_RETURN) = qc::VR_AGMR_Name (w).id ();
		// vr_ag_msp_arm, vr_agmr_s, vr_ag_msp_raw));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::melee_reach_trial_g_s_with,
		                 G->vr_agmr_trial,
		                 t0,
		                 F (OFS_RETURN),
		                 G->vr_ag_msp_len,
		                 G->vr_ag_msp_arm,
		                 G->vr_agmr_s,
		                 G->vr_ag_msp_raw)
		        .bits ())));
		// vr_agmr_phase = 1;
		G->vr_agmr_phase = 1.0f;
		// vr_agmr_at = time;
		G->vr_agmr_at = G->time;
		// vr_agmr_n = 0;
		G->vr_agmr_n = 0.0f;
		// vr_agmr_hits = 0;
		G->vr_agmr_hits = 0.0f;
		// vr_agmr_all = 0;
		G->vr_agmr_all = 0.0f;
		// vr_agmr_actat = 0;
		G->vr_agmr_actat = 0.0f;
		// vr_agmr_strikes = g.vr_ag_strikes;
		G->vr_agmr_strikes = E (g_)->vr_ag_strikes;
		// vr_agmr_dsum = 0;
		G->vr_agmr_dsum = 0.0f;
		// vr_agmr_dn = 0;
		G->vr_agmr_dn = 0.0f;
		// vr_agmr_dB = -1;
		G->vr_agmr_dB = -1.0f;
		// vr_agmr_tB = -1;
		G->vr_agmr_tB = -1.0f;
		// vr_agmr_dC0 = -1;
		G->vr_agmr_dC0 = -1.0f;
		// vr_agmr_dC = -1;
		G->vr_agmr_dC = -1.0f;
		// vr_agmr_stuck = 0;
		G->vr_agmr_stuck = 0.0f;
		// return;
		return;
	}
	// float done = FALSE;
	done = 0.0f;
	// if(!g || g.classname == "" || g.health <= 0)
	t0 = QCPP_ENOT (g_);
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (g_)->classname, qstr::empty);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (g_)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// vr_agmr_stuck = 1;
		G->vr_agmr_stuck = 1.0f;
		// done = TRUE;
		done = G->TRUE_;
		// else
		// pl.velocity_x = 0; // (you standing still)
	}
	else
	{
		QSETF (pl, fld::velocity, 769171, 0.0f);
		// pl.velocity_y = 0;
		QSETF (pl, fld::velocity_y, 769173, 0.0f);
		// VR_AGMR_Watch(pl, g);
		qc::VR_AGMR_Watch (Ent (pl), Ent (g_));
		// if(vr_agmr_phase == 3 && !vr_agmr_placed)
		t1 = !G->vr_agmr_placed;
		if ((G->vr_agmr_phase == 3.0f) && t1)
		{
			// vr_agmr_placed = fabs(VR_AGMR_Dist(g, pl) - vr_agmr_dC0) <= 4;
			F (OFS_RETURN) = qc::VR_AGMR_Dist (Ent (g_), Ent (pl));
			G->vr_agmr_placed = qbi::fabs (F (OFS_RETURN) - G->vr_agmr_dC0) <= 4.0f;
			// if(!vr_agmr_placed)
			if (!QI (G->vr_agmr_placed))
			{
				// VR_AGMR_PlaceYou(pl, g, vr_agmr_dC0);
				qc::VR_AGMR_PlaceYou (Ent (pl), Ent (g_), G->vr_agmr_dC0);
			}
			// float t = time - vr_agmr_at;
		}
		t = G->time - G->vr_agmr_at;
		// if(t > 12)
		if (t > 12.0f)
		{
			// VR_AGMR_Dist(g, pl)));
			F (OFS_RETURN) = qc::VR_AGMR_Dist (Ent (g_), Ent (pl));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::melee_reach_phase_g_timed_out, G->vr_agmr_phase, G->vr_agmr_n, F (OFS_RETURN)).bits ())));
			// vr_agmr_stuck = 1;
			G->vr_agmr_stuck = 1.0f;
			// done = TRUE;
			done = G->TRUE_;
			// else if(vr_agmr_phase == 1 && vr_agmr_n >= 3)
		}
		else
		{
			t1 = G->vr_agmr_n >= 3.0f;
			if ((G->vr_agmr_phase == 1.0f) && t1)
			{
				// VR_AGMR_PlaceYou(pl, g, VR_AGMR_Dist(g, pl) + 80);
				t0 = qc::VR_AGMR_Dist (Ent (g_), Ent (pl)) + 80.0f;
				qc::VR_AGMR_PlaceYou (Ent (pl), Ent (g_), t0);
				// vr_agmr_phase = 2;
				G->vr_agmr_phase = 2.0f;
				// vr_agmr_at = time;
				G->vr_agmr_at = G->time;
				// vr_agmr_n = 0;
				G->vr_agmr_n = 0.0f;
				// else if(vr_agmr_phase == 2 && vr_agmr_n >= 1)
			}
			else
			{
				t1 = G->vr_agmr_n >= 1.0f;
				if ((G->vr_agmr_phase == 2.0f) && t1)
				{
					// if(vr_agmr_s > 0)
					if (G->vr_agmr_s > 0.0f)
					{
						// vr_agmr_dC0 = max(36, vr_agmr_s - 24);
						G->vr_agmr_dC0 = qbi::max_ (36.0f, G->vr_agmr_s - 24.0f);
						// VR_AGMR_PlaceYou(pl, g, vr_agmr_dC0);
						qc::VR_AGMR_PlaceYou (Ent (pl), Ent (g_), G->vr_agmr_dC0);
						// vr_agmr_phase = 3;
						G->vr_agmr_phase = 3.0f;
						// vr_agmr_placed = 0;
						G->vr_agmr_placed = 0.0f;
						// vr_agmr_at = time;
						G->vr_agmr_at = G->time;
						// vr_agmr_n = 0;
						G->vr_agmr_n = 0.0f;
						// else
						// done = TRUE;
					}
					else
					{
						done = G->TRUE_;
						// else if(vr_agmr_phase == 3 && vr_agmr_n >= 1)
					}
				}
				else
				{
					t1 = G->vr_agmr_n >= 1.0f;
					if ((G->vr_agmr_phase == 3.0f) && t1)
					{
						// done = TRUE;
						done = G->TRUE_;
					}
					// if(!done)
				}
			}
		}
	}
	if (!QI (done))
	{
		// return;
		return;
	}
	// float dA = vr_agmr_dn > 0 ? vr_agmr_dsum / vr_agmr_dn : -1;
	if (G->vr_agmr_dn > 0.0f)
	{
		ternary = G->vr_agmr_dsum / G->vr_agmr_dn;
	}
	else
	{
		ternary = -1.0f;
	}
	dA = ternary;
	// float standOk = vr_agmr_s > 0 ? fabs(dA - vr_agmr_s) <= 8 : dA > 0 && dA <= 62;
	if (G->vr_agmr_s > 0.0f)
	{
		ternary_77508 = QI (qbi::fabs (dA - G->vr_agmr_s) <= 8.0f);
	}
	else
	{
		t1 = dA <= 62.0f;
		ternary_77508 = QI ((dA > 0.0f) && t1);
	}
	standOk = QF (ternary_77508);
	// float heldOk = vr_agmr_s <= 0 || (vr_agmr_dC > 0 && vr_agmr_dC <= vr_agmr_dC0 + 6);
	heldOk = G->vr_agmr_s <= 0.0f || (G->vr_agmr_dC > 0.0f && G->vr_agmr_dC <= (G->vr_agmr_dC0 + 6.0f));
	// float ok = !vr_agmr_stuck && vr_agmr_all > 0 && vr_agmr_hits == vr_agmr_all && standOk && heldOk;
	t0 = (!G->vr_agmr_stuck) && (G->vr_agmr_all > 0.0f);
	ok = ((t0 && (G->vr_agmr_hits == G->vr_agmr_all)) && standOk) && heldOk;
	// string inC = vr_agmr_s > 0 ? sprintf("stepped in to %.0f, it struck from %.1f", vr_agmr_dC0, vr_agmr_dC) :
	if (G->vr_agmr_s > 0.0f)
	{
		t0 = bi::sprintf (qstr::stepped_in_to_0f_it_struck, G->vr_agmr_dC0, G->vr_agmr_dC).bits ();
		ternary_77512 = QI (t0);
		// "no standoff";
	}
	else
	{
		ternary_77512 = qstr::no_standoff.id ();
	}
	inC = ternary_77512;
	// string what = sprintf("melee reach: %s %s: standoff %.0f, stood %.1f as its blows landed; ", VR_AGMR_Kind(k),
	// VR_AGMR_Name(w), vr_agmr_s, dA);
	t0 = qc::VR_AGMR_Kind (k).bits ();
	I (OFS_RETURN) = qc::VR_AGMR_Name (w).id ();
	what = bi::sprintf (qstr::melee_reach_s_s_standoff_0f, t0, F (OFS_RETURN), G->vr_agmr_s, dA).id ();
	// "you:", vr_agmr_tB, vr_agmr_dB, inC, vr_agmr_hits, vr_agmr_all)), ok);
	bi::sprintf (qstr::backed_off_it_attacked_again_after, G->vr_agmr_tB, G->vr_agmr_dB, inC, G->vr_agmr_hits, G->vr_agmr_all);
	qc::VR_AGT_Check (Str (QI (bi::strcat (Str (what), Str (QI (F (OFS_RETURN)))).bits ())), ok);
	// if(g && g.classname != "") { VR_AGT_Remove(g); }
	if (g_)
	{
		t0 = QCPP_SNE (E (g_)->classname, qstr::empty);
	}
	if (QF (g_) && t0)
	{
		qc::VR_AGT_Remove (Ent (g_));
	}
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// vr_agmr_trial = vr_agmr_trial + 1;
	G->vr_agmr_trial = G->vr_agmr_trial + 1.0f;
	// vr_agmr_phase = 0;
	G->vr_agmr_phase = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGMR_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGMR_Wid (F (OFS_PARM0));
}
void VR_AGMR_Flags ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGMR_Flags (F (OFS_PARM0));
}
void VR_AGMR_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGMR_Name (F (OFS_PARM0)).id ();
}
void VR_AGMR_Kind ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGMR_Kind (F (OFS_PARM0)).id ();
}
void VR_AGMR_Dist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGMR_Dist (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AGMR_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGMR_Spawn (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3)).ofs ();
}
void VR_AGMR_PlaceYou ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGMR_PlaceYou (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGMR_Watch ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGMR_Watch (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGMR_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGMR_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
