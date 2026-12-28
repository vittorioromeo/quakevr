// vr_armedgrunt_coopdisarm_test.cpp -- the game code of QuakeC's vr_armedgrunt_coopdisarm_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_coopdisarm_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGCD_Clients = 20982;
constexpr int VR_AGCD_MapGrunt = 20983;
constexpr int VR_AGCD_Gap = 20984;
constexpr int VR_AGCD_Blast = 20985;
constexpr int VR_AGCD_Frame = 20986;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm coopdisarm_an_armed_grunt_to_try {72952}; // "coopdisarm: an armed grunt to try"
constexpr game::StrImm coopdisarm_blast_g_health_g_g {72956}; // "coopdisarm: blast %g: health %g -> %g"
constexpr game::StrImm coopdisarm_hurt_while_disarmed_health_g {
    72954}; // "coopdisarm: hurt while disarmed: health %g -> %g by %s (%s)"
constexpr game::StrImm coopdisarm_its_gun_shot_out_g {72953}; // "coopdisarm: its gun shot out (%g blasts, health %g, coop ..."
constexpr game::StrImm coopdisarm_killed_after_its_disarm_g {72955}; // "coopdisarm: killed after its disarm (%g blasts, health %g..."
constexpr game::StrImm coopdisarm_the_map_s_s_replacement {72951}; // "coopdisarm: the map's %s (replacement %g) with %s"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_armedgrunt_coopdisarm_test.qc:19
float VR_AGCD_Clients ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGCD_Clients);
	float n = 0.0f;
	int c = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && c)
	{
		n = n + 1.0f;
		c = bi::find (Ent (c), fld::classname, qstr::player).ofs ();
	}
	return n;
}

// vr_armedgrunt_coopdisarm_test.qc:32
Ent VR_AGCD_MapGrunt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGCD_MapGrunt);
	int p = G->vr_agt_player.ofs ();
	int best = G->world.ofs ();
	float bestDist = 100000.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->vr_ag && (E (e)->health > 0.0f) && E (e)->vr_ag_prop.bits () &&
		    (qbi::vlen (E (e)->origin - E (p)->origin) < bestDist))
		{
			best = e;
			bestDist = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (!best)
	{
		return G->world;
	}
	bi::makevectors (E (p)->angles);
	glm::vec3 fw = G->v_forward;
	fw.z = 0.0f;
	fw = qbi::normalize (fw);
	bi::traceline (E (p)->origin, E (p)->origin + (fw * 200.0f), 1.0f, Ent (p));
	glm::vec3 at = G->trace_endpos - (fw * 24.0f);
	bi::setorigin (Ent (best), at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (best, fld::angles_y, 716649, F (OFS_RETURN));
	return Ent (best);
}

// vr_armedgrunt_coopdisarm_test.qc:62
float VR_AGCD_Gap ()
{
	const FnFrame frame (fnum::VR_AGCD_Gap);
	// float() VR_AGCD_Gap = { return 0.25; };
	return 0.25f;
}

// vr_armedgrunt_coopdisarm_test.qc:66
void VR_AGCD_Blast (glm::vec3 at, glm::vec3 spread)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGCD_Blast);
	int pl = G->vr_agt_player.ofs ();
	glm::vec3 eye = E (pl)->origin + E (pl)->view_ofs;
	glm::vec3 dir = qbi::normalize (at - eye);
	glm::vec3 from = at - (dir * 96.0f);
	const SelfScope selfScope {Ent (pl)};
	G->vr_pellet_damage = qbi::cvar_hget (G->cvarh_vr_dmg_shotgun);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
	G->vr_tracer_hand = qk::cVR_MainHand;
	G->vr_tracer_from = from;
	qc::FireBulletsImpl (6.0f, dir, spread, from, 2048.0f, 0.0f, true);
	qc::VR_Hit_End ();
	G->vr_pellet_damage = 0.0f;
}

// vr_armedgrunt_coopdisarm_test.qc:84
void VR_AGCD_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGCD_Frame);
	float t2 = F (87702); // (read before written on a path: the VM's slot)
	[[maybe_unused]] int p;
	p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGT_ClearWeapons ();
		// (a map's own: its nearest armed grunt, a replacement, brought ahead)
		if ((float)((int)qbi::cvar_hget (G->cvarh_scratch3) & (int)1.0f))
		{
			G->vr_agt_grunt = qc::VR_AGCD_MapGrunt ();
			qc::VR_AGT_Print (game::Str (
			    QI (bi::sprintf (qstr::coopdisarm_the_map_s_s_replacement,
			                     E (G->vr_agt_grunt)->classname.bits (),
			                     E (G->vr_agt_grunt)->vr_agr,
			                     E (E (G->vr_agt_grunt)->vr_ag_prop)->netname.bits ())
			            .bits ())));
		}
		else
		{
			G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 200.0f);
		}
		G->vr_agcd_until = G->time + 0.600000024f;
		G->vr_agt_step = 1.0f;
		if (!G->vr_agt_grunt)
		{
			qc::VR_AGT_Check (qstr::coopdisarm_an_armed_grunt_to_try, 0.0f);
			G->vr_agt_step = 5.0f;
		}
		return;
	}
	// (its spawn's last step: walkmonster_start_go)
	if (G->vr_agt_step == 1.0f)
	{
		if (G->time < G->vr_agcd_until)
		{
			return;
		}
		qc::VR_AGT_Hunt (Ent (g_));
		G->vr_agcd_h0 = E (g_)->health;
		// (pellets past its gun into its body don't kill it before its disarm: its health back after)
		Ent (g_).set (&qfields::health, 1000.0f);
		G->vr_agcd_until = G->time + 15.0f;
		G->vr_agcd_next = G->time;
		G->vr_agcd_shots = 0.0f;
		G->vr_agt_step = 2.0f;
		return;
	}
	// its gun shot out
	if (G->vr_agt_step == 2.0f)
	{
		if (QCPP_ENOT (E (g_)->vr_ag_prop) || (E (g_)->health <= 0.0f) || (G->time > G->vr_agcd_until))
		{
			if (E (g_)->health > 0.0f)
			{
				Ent (g_).set (&qfields::health, G->vr_agcd_h0);
			}
			F (OFS_RETURN) = qc::VR_AGCD_Clients ();
			bi::sprintf (qstr::coopdisarm_its_gun_shot_out_g, G->vr_agcd_shots, E (g_)->health, G->coop, F (OFS_RETURN));
			float t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
			float t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = E (g_)->health > 0.0f;
			}
			qc::VR_AGT_Check (game::Str (QI (t1)), float (t0 && t2));
			// (disarmed a while: seeking a weapon, its fists)
			G->vr_agcd_until = G->time + qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_scratch4));
			G->vr_agt_step = 3.0f;
			G->vr_agcd_h0 = E (g_)->health;
			t0 = E (g_)->vr_ag_prop.bits ();
			if (!QI (t0))
			{
				t1 = E (g_)->health <= 0.0f;
			}
			if (t0 || t1)
			{
				G->vr_agt_step = 5.0f;
			}
			return;
		}
		if (G->time >= G->vr_agcd_next)
		{
			qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
			// (all on its gun: its body spared)
			qc::VR_AGCD_Blast ((G->vr_ag_wa + G->vr_ag_wb) * 0.5f, glm::vec3 (0.0f, 0.0f, 0.0f));
			G->vr_agcd_shots = G->vr_agcd_shots + 1.0f;
			float t91 = qc::VR_AGCD_Gap ();
			G->vr_agcd_next = G->time + t91;
		}
		return;
	}
	// (a while disarmed; scratch4 seconds: its fists, its seek)
	if (G->vr_agt_step == 3.0f)
	{
		// (who hurt it meanwhile: a bot's shots, its fall)
		if (E (g_)->health != G->vr_agcd_h0)
		{
			qc::VR_AGT_Print (game::Str (
			    QI (bi::sprintf (qstr::coopdisarm_hurt_while_disarmed_health_g,
			                     G->vr_agcd_h0,
			                     E (g_)->health,
			                     E (G->damage_attacker)->classname.bits (),
			                     E (G->damage_attacker)->netname.bits ())
			            .bits ())));
			G->vr_agcd_h0 = E (g_)->health;
		}
		if (E (g_)->health <= 0.0f)
		{
			// (killed meanwhile: it could die)
			G->vr_agt_step = 4.0f;
			return;
		}
		if (G->time < G->vr_agcd_until)
		{
			return;
		}
		G->vr_agcd_h0 = E (g_)->health;
		G->vr_agcd_shots = 0.0f;
		G->vr_agcd_next = G->time;
		G->vr_agcd_until = G->time + 10.0f;
		G->vr_agt_step = 4.0f;
		return;
	}
	// killed by blasts on its body
	if (G->vr_agt_step == 4.0f)
	{
		if ((E (g_)->health <= 0.0f) || (G->time > G->vr_agcd_until))
		{
			bi::sprintf (qstr::coopdisarm_killed_after_its_disarm_g,
			             G->vr_agcd_shots,
			             G->vr_agcd_h0,
			             E (g_)->health,
			             E (g_)->takedamage);
			qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float (E (g_)->health <= 0.0f));
			G->vr_agt_step = 5.0f;
			return;
		}
		if (G->time >= G->vr_agcd_next)
		{
			float h = E (g_)->health;
			qc::VR_AGCD_Blast (E (g_)->origin + glm::vec3 (0.0f, 0.0f, 8.0f),
			                   glm::vec3 (0.00999999978f, 0.00999999978f, 0.0f));
			G->vr_agcd_shots = G->vr_agcd_shots + 1.0f;
			if (G->vr_agcd_shots <= 3.0f)
			{
				qc::VR_AGT_Print (game::Str (
				    QI (bi::sprintf (qstr::coopdisarm_blast_g_health_g_g, G->vr_agcd_shots, h, E (g_)->health).bits ())));
			}
			float t92 = qc::VR_AGCD_Gap ();
			G->vr_agcd_next = G->time + t92;
		}
		return;
	}
	G->vr_agt_grunt = G->world;
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
