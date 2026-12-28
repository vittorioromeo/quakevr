// vr_armedgrunt_reach_test.cpp -- the game code of QuakeC's vr_armedgrunt_reach_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_reach_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int velocity = 16;
constexpr int v_angle_y = 71;
constexpr int velocity_y = 17;
} // namespace fld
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
		ternary = qk::QVR_WPNFLAG_USE_SECONDARY_AMMO;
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
	glm::vec3 to = E (a)->origin - E (b)->origin;
	to.z = 0.0f;
	return qbi::vlen (to);
}

// vr_armedgrunt_reach_test.qc:60
Ent VR_AGMR_Spawn (float k, float wid, float flags, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMR_Spawn);
	int p = G->vr_agt_player.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->vr_agmr_yaw);
	glm::vec3 at = E (p)->origin + (G->v_forward * dist);
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 768909, F (OFS_RETURN));
	game::self ().set (&qfields::weapon, wid);
	game::self ().set (&qfields::weaponflags, flags);
	qc::VR_AM_Spawn (k);
	int g_ = G->self.ofs ();
	G->self = Ent (oldself);
	return Ent (g_);
}

// vr_armedgrunt_reach_test.qc:78
void VR_AGMR_PlaceYou (Ent pl, Ent g_, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMR_PlaceYou);
	glm::vec3 to = E (pl)->origin - E (g_)->origin;
	to.z = 0.0f;
	glm::vec3 v0 = E (g_)->origin;
	glm::vec3 v1 = qbi::normalize (to) * d;
	glm::vec3 at = v0 + v1;
	at.z = E (pl)->origin.z;
	bi::setorigin (pl, at);
	pl.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_armedgrunt_reach_test.qc:89
void VR_AGMR_Watch (Ent pl, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMR_Watch);
	float d = qc::VR_AGMR_Dist (g_, pl);
	if (E (g_)->vr_ag_strikes != G->vr_agmr_strikes)
	{
		G->vr_agmr_strikes = E (g_)->vr_ag_strikes;
		if ((G->vr_agmr_actat && (!G->vr_agmr_struck)) && (G->vr_agmr_actph == G->vr_agmr_phase))
		{
			G->vr_agmr_struck = 1.0f;
			if (G->vr_agmr_phase == 1.0f)
			{
				G->vr_agmr_dsum = G->vr_agmr_dsum + d;
				G->vr_agmr_dn = G->vr_agmr_dn + 1.0f;
			}
			else if (G->vr_agmr_phase == 2.0f)
			{
				G->vr_agmr_dB = d;
			}
			else
			{
				G->vr_agmr_dC = d;
			}
		}
	}
	float on = ((E (g_)->vr_ag_act != 0.0f) && (E (g_)->vr_ag_act != qk::VR_AGP_SHOVE)) &&
	           E (g_)->vr_ag_act != qk::VR_AGP_CAST;
	float t0 = (G->vr_agmr_actat != 0.0f) && (!on || E (g_)->vr_ag_act_at != G->vr_agmr_actat);
	if ((G->vr_agmr_actat && t0) && (G->vr_agmr_actph != G->vr_agmr_phase))
	{
		// (begun before you moved: not the phase's)
		G->vr_agmr_actat = 0.0f;
	}
	if (G->vr_agmr_actat && (G->vr_agmr_actat != 0.0f) && (!on || E (g_)->vr_ag_act_at != G->vr_agmr_actat))
	{
		float hit = G->vr_ag_player_dmg > G->vr_agmr_dmg0;
		G->vr_agmr_hits = G->vr_agmr_hits + hit;
		G->vr_agmr_all = G->vr_agmr_all + 1.0f;
		G->vr_agmr_n = G->vr_agmr_n + 1.0f;
		if (!QI (hit))
		{
			glm::vec3 dir = qbi::normalize (E (g_)->handvel);
			bi::traceline (E (g_)->handpos - (dir * 6.0f), E (g_)->handpos + (dir * 85.0f), qk::MOVE_HITMODEL_MELEE, g_);
			int met = bi::sprintf (qstr::the_line_met_s_at_2f, E (G->trace_ent)->classname.bits (), G->trace_fraction, G->vr_drp_parries)
			              .id ();
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::melee_reach_an_attack_missed_phase,
			                 G->vr_agmr_phase,
			                 G->vr_agmr_d0,
			                 d,
			                 E (g_)->handpos - E (pl)->origin,
			                 E (g_)->muzzlepos - E (pl)->origin,
			                 dir,
			                 met)
			        .bits ())));
		}
		G->vr_agmr_actat = 0.0f;
	}
	if (on && (!G->vr_agmr_actat))
	{
		G->vr_agmr_actat = E (g_)->vr_ag_act_at;
		G->vr_agmr_actph = G->vr_agmr_phase;
		G->vr_agmr_dmg0 = G->vr_ag_player_dmg;
		G->vr_agmr_struck = 0.0f;
		G->vr_agmr_d0 = d;
		if ((G->vr_agmr_phase == 2.0f) && (G->vr_agmr_tB < 0.0f))
		{
			G->vr_agmr_tB = G->time - G->vr_agmr_at;
		}
	}
}

// vr_armedgrunt_reach_test.qc:143
void VR_AGMR_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGMR_Frame);
	int ternary_77512;
	int pl = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if ((G->vr_agmr_trial == 0.0f) && (G->vr_agmr_phase == 0.0f) && !G->vr_agmr_yaw)
	{
		G->vr_agmr_home = E (pl)->origin;
		G->vr_agmr_yaw = E (pl)->angles.y + 0.00100000005f;
	}
	float t0 = G->vr_agmr_trial >= qk::VR_AGMR_N;
	if (QI (t0))
	{
		if (g_)
		{
			t0 = QCPP_SNE (E (g_)->classname, qstr::empty);
		}
		if (QF (g_) && t0)
		{
			qc::VR_AGT_Remove (Ent (g_));
		}
		qc::VR_AGT_ClearWeapons ();
		G->vr_agmr_trial = 0.0f;
		G->vr_agmr_yaw = 0.0f;
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		return;
	}
	float k = qbi::floor (G->vr_agmr_trial / qk::VR_AGMR_WEAPONS);
	float w = G->vr_agmr_trial - (k * qk::VR_AGMR_WEAPONS);
	t0 = G->vr_agmr_phase == 0.0f;
	if (QI (t0))
	{
		if (g_)
		{
			t0 = QCPP_SNE (E (g_)->classname, qstr::empty);
		}
		if (QF (g_) && t0 && (E (g_)->health > 0.0f))
		{
			qc::VR_AGT_Remove (Ent (g_));
		}
		qc::VR_AGT_ClearWeapons ();
		qc::VR_AGPT_EmptyHand (Ent (pl));
		QSETF (pl, fld::angles_y, 769098, G->vr_agmr_yaw);
		QSETF (pl, fld::v_angle_y, 769100, G->vr_agmr_yaw);
		Ent (pl).set (&qfields::fixangle, 1.0f);
		bi::setorigin (Ent (pl), G->vr_agmr_home);
		Ent (pl).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		t0 = qc::VR_AGMR_Wid (w);
		G->vr_agt_grunt = qc::VR_AGMR_Spawn (k, t0, qc::VR_AGMR_Flags (w), 160.0f);
		g_ = G->vr_agt_grunt.ofs ();
		qc::VR_AGT_Hunt (Ent (g_));
		G->vr_agmr_s = qc::VR_AG_MeleeStandoff (Ent (g_));
		t0 = qc::VR_AGMR_Kind (k).bits ();
		int t90 = qc::VR_AGMR_Name (w).id ();
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::melee_reach_trial_g_s_with,
		                 G->vr_agmr_trial,
		                 t0,
		                 QF (t90),
		                 G->vr_ag_msp_len,
		                 G->vr_ag_msp_arm,
		                 G->vr_agmr_s,
		                 G->vr_ag_msp_raw)
		        .bits ())));
		G->vr_agmr_phase = 1.0f;
		G->vr_agmr_at = G->time;
		G->vr_agmr_n = 0.0f;
		G->vr_agmr_hits = 0.0f;
		G->vr_agmr_all = 0.0f;
		G->vr_agmr_actat = 0.0f;
		G->vr_agmr_strikes = E (g_)->vr_ag_strikes;
		G->vr_agmr_dsum = 0.0f;
		G->vr_agmr_dn = 0.0f;
		G->vr_agmr_dB = -1.0f;
		G->vr_agmr_tB = -1.0f;
		G->vr_agmr_dC0 = -1.0f;
		G->vr_agmr_dC = -1.0f;
		G->vr_agmr_stuck = 0.0f;
		return;
	}
	float done = 0.0f;
	if (QCPP_ENOT (g_) || QCPP_SEQ (E (g_)->classname, qstr::empty) || (E (g_)->health <= 0.0f))
	{
		G->vr_agmr_stuck = 1.0f;
		done = 1.0f;
		// (you standing still)
	}
	else
	{
		QSETF (pl, fld::velocity, 769171, 0.0f);
		QSETF (pl, fld::velocity_y, 769173, 0.0f);
		qc::VR_AGMR_Watch (Ent (pl), Ent (g_));
		if ((G->vr_agmr_phase == 3.0f) && !G->vr_agmr_placed)
		{
			float t91 = qc::VR_AGMR_Dist (Ent (g_), Ent (pl));
			G->vr_agmr_placed = qbi::fabs (t91 - G->vr_agmr_dC0) <= 4.0f;
			if (!QI (G->vr_agmr_placed))
			{
				qc::VR_AGMR_PlaceYou (Ent (pl), Ent (g_), G->vr_agmr_dC0);
			}
		}
		float t = G->time - G->vr_agmr_at;
		if (t > 12.0f)
		{
			float t92 = qc::VR_AGMR_Dist (Ent (g_), Ent (pl));
			qc::VR_AGT_Print (Str (
			    QI (bi::sprintf (qstr::melee_reach_phase_g_timed_out, G->vr_agmr_phase, G->vr_agmr_n, t92).bits ())));
			G->vr_agmr_stuck = 1.0f;
			done = 1.0f;
		}
		else
		{
			if ((G->vr_agmr_phase == 1.0f) && (G->vr_agmr_n >= 3.0f))
			{
				qc::VR_AGMR_PlaceYou (Ent (pl), Ent (g_), qc::VR_AGMR_Dist (Ent (g_), Ent (pl)) + 80.0f);
				G->vr_agmr_phase = 2.0f;
				G->vr_agmr_at = G->time;
				G->vr_agmr_n = 0.0f;
			}
			else
			{
				if ((G->vr_agmr_phase == 2.0f) && (G->vr_agmr_n >= 1.0f))
				{
					if (G->vr_agmr_s > 0.0f)
					{
						G->vr_agmr_dC0 = qbi::max_ (36.0f, G->vr_agmr_s - 24.0f);
						qc::VR_AGMR_PlaceYou (Ent (pl), Ent (g_), G->vr_agmr_dC0);
						G->vr_agmr_phase = 3.0f;
						G->vr_agmr_placed = 0.0f;
						G->vr_agmr_at = G->time;
						G->vr_agmr_n = 0.0f;
					}
					else
					{
						done = 1.0f;
					}
				}
				else
				{
					if ((G->vr_agmr_phase == 3.0f) && (G->vr_agmr_n >= 1.0f))
					{
						done = 1.0f;
					}
				}
			}
		}
	}
	if (!QI (done))
	{
		return;
	}
	float dA = G->vr_agmr_dn > 0.0f ? G->vr_agmr_dsum / G->vr_agmr_dn : -1.0f;
	int ternary_77508 = G->vr_agmr_s > 0.0f ? QI (qbi::fabs (dA - G->vr_agmr_s) <= 8.0f) : QI ((dA > 0.0f) && (dA <= 62.0f));
	float standOk = QF (ternary_77508);
	float heldOk = G->vr_agmr_s <= 0.0f || (G->vr_agmr_dC > 0.0f && G->vr_agmr_dC <= (G->vr_agmr_dC0 + 6.0f));
	float ok = (((!G->vr_agmr_stuck) && (G->vr_agmr_all > 0.0f) && (G->vr_agmr_hits == G->vr_agmr_all)) && standOk) &&
	           heldOk;
	if (G->vr_agmr_s > 0.0f)
	{
		t0 = bi::sprintf (qstr::stepped_in_to_0f_it_struck, G->vr_agmr_dC0, G->vr_agmr_dC).bits ();
		ternary_77512 = QI (t0);
	}
	else
	{
		ternary_77512 = qstr::no_standoff.id ();
	}
	int inC = ternary_77512;
	t0 = qc::VR_AGMR_Kind (k).bits ();
	I (OFS_RETURN) = qc::VR_AGMR_Name (w).id ();
	int what = bi::sprintf (qstr::melee_reach_s_s_standoff_0f, t0, F (OFS_RETURN), G->vr_agmr_s, dA).id ();
	bi::sprintf (qstr::backed_off_it_attacked_again_after, G->vr_agmr_tB, G->vr_agmr_dB, inC, G->vr_agmr_hits, G->vr_agmr_all);
	qc::VR_AGT_Check (Str (QI (bi::strcat (Str (what), Str (QI (F (OFS_RETURN)))).bits ())), ok);
	if (g_)
	{
		t0 = QCPP_SNE (E (g_)->classname, qstr::empty);
	}
	if (QF (g_) && t0)
	{
		qc::VR_AGT_Remove (Ent (g_));
	}
	G->vr_agt_grunt = G->world;
	G->vr_agmr_trial = G->vr_agmr_trial + 1.0f;
	G->vr_agmr_phase = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
