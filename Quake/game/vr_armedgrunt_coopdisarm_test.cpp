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

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float n;
	int c;
	// float n = 0;
	n = 0.0f;
	// entity c = VR_Player();
	c = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(c)
	for (;;)
	{
		frame.loop ();
		if (!c)
			break;
		// n = n + 1;
		n = n + 1.0f;
		// c = VR_NextPlayer(c);
		c = bi::find (Ent (c), fld::classname, qstr::player).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_armedgrunt_coopdisarm_test.qc:32
Ent VR_AGCD_MapGrunt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGCD_MapGrunt);
	float bestDist, t0, t2;
	int p, best, e;
	glm::vec3 fw, at;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_ag && e.health > 0 && e.vr_ag_prop && vlen(e.origin - p.origin) < bestDist)
		t0 = E (e)->vr_ag;
		t2 = t0 != 0.0f;
		if (QI (t2))
		{
			t2 = E (e)->health > 0.0f;
		}
		t0 = t0 && t2;
		t2 = E (e)->vr_ag_prop.bits ();
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = qbi::vlen (E (e)->origin - E (p)->origin) < bestDist;
		}
		if (t0 && t2)
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - p.origin);
			bestDist = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// if(!best)
	if (!best)
	{
		// return world;
		return G->world;
	}
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// traceline(p.origin, p.origin + fw * 200, TRUE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (fw * 200.0f), 1.0f, Ent (p));
	// vector at = trace_endpos - fw * 24;
	at = G->trace_endpos - (fw * 24.0f);
	// setorigin(best, at);
	bi::setorigin (Ent (best), at);
	// best.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (best, fld::angles_y, 716649, F (OFS_RETURN));
	// return best;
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
	int pl;
	glm::vec3 eye, dir, from;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// vector eye = pl.origin + pl.view_ofs;
	eye = E (pl)->origin + E (pl)->view_ofs;
	// vector dir = normalize(at - eye);
	dir = qbi::normalize (at - eye);
	// vector from = at - dir * 96;
	from = at - (dir * 96.0f);
	// entity oldself = self;
	// self = pl;
	const SelfScope selfScope {Ent (pl)};
	// vr_pellet_damage = cvar_hget(cvarh_vr_dmg_shotgun);
	G->vr_pellet_damage = qbi::cvar_hget (G->cvarh_vr_dmg_shotgun);
	// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
	// vr_tracer_hand = cVR_MainHand;
	G->vr_tracer_hand = qk::cVR_MainHand;
	// vr_tracer_from = from;
	G->vr_tracer_from = from;
	// FireBulletsImpl(6, dir, spread, from, 2048, FALSE);
	qc::FireBulletsImpl (6.0f, dir, spread, from, 2048.0f, 0.0f, true);
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// vr_pellet_damage = 0;
	G->vr_pellet_damage = 0.0f;
	// self = oldself;
	// };
}

// vr_armedgrunt_coopdisarm_test.qc:84
void VR_AGCD_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGCD_Frame);
	float t1 = F (87701); // (read before written on a path: the VM's slot)
	float t2 = F (87702); // (read before written on a path: the VM's slot)
	float h, t0;
	[[maybe_unused]] int p;
	int g_;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// if(cvar_hget(cvarh_scratch3) & 1) // (a map's own: its nearest armed grunt, a replacement, brought ahead)
		t0 = (float)((int)qbi::cvar_hget (G->cvarh_scratch3) & (int)1.0f);
		if (t0 != 0.0f)
		{
			// vr_agt_grunt = VR_AGCD_MapGrunt();
			G->vr_agt_grunt = qc::VR_AGCD_MapGrunt ();
			// vr_agt_grunt.vr_agr, vr_agt_grunt.vr_ag_prop.netname));
			qc::VR_AGT_Print (game::Str (
			    QI (bi::sprintf (qstr::coopdisarm_the_map_s_s_replacement,
			                     E (G->vr_agt_grunt)->classname.bits (),
			                     E (G->vr_agt_grunt)->vr_agr,
			                     E (E (G->vr_agt_grunt)->vr_ag_prop)->netname.bits ())
			            .bits ())));
			// else
			// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 200);
		}
		else
		{
			G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 200.0f);
			// vr_agcd_until = time + 0.6;
		}
		G->vr_agcd_until = G->time + 0.600000024f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// if(!vr_agt_grunt)
		if (!G->vr_agt_grunt)
		{
			// VR_AGT_Check("coopdisarm: an armed grunt to try", FALSE);
			qc::VR_AGT_Check (qstr::coopdisarm_an_armed_grunt_to_try, 0.0f);
			// vr_agt_step = 5;
			G->vr_agt_step = 5.0f;
		}
		// return;
		return;
	}
	// if(vr_agt_step == 1) // (its spawn's last step: walkmonster_start_go)
	if (G->vr_agt_step == 1.0f)
	{
		// if(time < vr_agcd_until) { return; }
		if (G->time < G->vr_agcd_until)
		{
			return;
		}
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_agcd_h0 = g.health;
		G->vr_agcd_h0 = E (g_)->health;
		// g.health = 1000; // (pellets past its gun into its body don't kill it before its disarm: its health back after)
		Ent (g_).set (&qfields::health, 1000.0f);
		// vr_agcd_until = time + 15;
		G->vr_agcd_until = G->time + 15.0f;
		// vr_agcd_next = time;
		G->vr_agcd_next = G->time;
		// vr_agcd_shots = 0;
		G->vr_agcd_shots = 0.0f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2) // its gun shot out
	if (G->vr_agt_step == 2.0f)
	{
		// if(!g.vr_ag_prop || g.health <= 0 || time > vr_agcd_until)
		t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
		if (!QI (t0))
		{
			t1 = E (g_)->health <= 0.0f;
		}
		t0 = t0 || t1;
		if (t0 || (G->time > G->vr_agcd_until))
		{
			// if(g.health > 0)
			if (E (g_)->health > 0.0f)
			{
				// g.health = vr_agcd_h0;
				Ent (g_).set (&qfields::health, G->vr_agcd_h0);
			}
			// g.health, coop, VR_AGCD_Clients()),!g.vr_ag_prop && g.health > 0);
			F (OFS_RETURN) = qc::VR_AGCD_Clients ();
			bi::sprintf (qstr::coopdisarm_its_gun_shot_out_g, G->vr_agcd_shots, E (g_)->health, G->coop, F (OFS_RETURN));
			t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = E (g_)->health > 0.0f;
			}
			qc::VR_AGT_Check (game::Str (QI (t1)), float (t0 && t2));
			// vr_agcd_until = time + max(1, cvar_hget(cvarh_scratch4)); // (disarmed a while: seeking a weapon, its fists)
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_scratch4);
			G->vr_agcd_until = G->time + qbi::max_ (1.0f, F (OFS_RETURN));
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
			// vr_agcd_h0 = g.health;
			G->vr_agcd_h0 = E (g_)->health;
			// if(g.vr_ag_prop || g.health <= 0)
			t0 = E (g_)->vr_ag_prop.bits ();
			if (!QI (t0))
			{
				t1 = E (g_)->health <= 0.0f;
			}
			if (t0 || t1)
			{
				// vr_agt_step = 5;
				G->vr_agt_step = 5.0f;
			}
			// return;
			return;
		}
		// if(time >= vr_agcd_next)
		if (G->time >= G->vr_agcd_next)
		{
			// VR_AG_WeaponLine(g.vr_ag_prop);
			qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
			// VR_AGCD_Blast((vr_ag_wa + vr_ag_wb) * 0.5, '0 0 0'); // (all on its gun: its body spared)
			qc::VR_AGCD_Blast ((G->vr_ag_wa + G->vr_ag_wb) * 0.5f, glm::vec3 (0.0f, 0.0f, 0.0f));
			// vr_agcd_shots = vr_agcd_shots + 1;
			G->vr_agcd_shots = G->vr_agcd_shots + 1.0f;
			// vr_agcd_next = time + VR_AGCD_Gap();
			F (OFS_RETURN) = qc::VR_AGCD_Gap ();
			G->vr_agcd_next = G->time + F (OFS_RETURN);
		}
		// return;
		return;
	}
	// if(vr_agt_step == 3) // (a while disarmed; scratch4 seconds: its fists, its seek)
	if (G->vr_agt_step == 3.0f)
	{
		// if(g.health != vr_agcd_h0) // (who hurt it meanwhile: a bot's shots, its fall)
		if (E (g_)->health != G->vr_agcd_h0)
		{
			// damage_attacker.classname, damage_attacker.netname));
			qc::VR_AGT_Print (game::Str (
			    QI (bi::sprintf (qstr::coopdisarm_hurt_while_disarmed_health_g,
			                     G->vr_agcd_h0,
			                     E (g_)->health,
			                     E (G->damage_attacker)->classname.bits (),
			                     E (G->damage_attacker)->netname.bits ())
			            .bits ())));
			// vr_agcd_h0 = g.health;
			G->vr_agcd_h0 = E (g_)->health;
		}
		// if(g.health <= 0)
		if (E (g_)->health <= 0.0f)
		{
			// vr_agt_step = 4; // (killed meanwhile: it could die)
			G->vr_agt_step = 4.0f;
			// return;
			return;
		}
		// if(time < vr_agcd_until) { return; }
		if (G->time < G->vr_agcd_until)
		{
			return;
		}
		// vr_agcd_h0 = g.health;
		G->vr_agcd_h0 = E (g_)->health;
		// vr_agcd_shots = 0;
		G->vr_agcd_shots = 0.0f;
		// vr_agcd_next = time;
		G->vr_agcd_next = G->time;
		// vr_agcd_until = time + 10;
		G->vr_agcd_until = G->time + 10.0f;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 4) // killed by blasts on its body
	if (G->vr_agt_step == 4.0f)
	{
		// if(g.health <= 0 || time > vr_agcd_until)
		if ((E (g_)->health <= 0.0f) || (G->time > G->vr_agcd_until))
		{
			// vr_agcd_shots, vr_agcd_h0, g.health, g.takedamage), g.health <= 0);
			bi::sprintf (qstr::coopdisarm_killed_after_its_disarm_g,
			             G->vr_agcd_shots,
			             G->vr_agcd_h0,
			             E (g_)->health,
			             E (g_)->takedamage);
			qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float (E (g_)->health <= 0.0f));
			// vr_agt_step = 5;
			G->vr_agt_step = 5.0f;
			// return;
			return;
		}
		// if(time >= vr_agcd_next)
		if (G->time >= G->vr_agcd_next)
		{
			// float h = g.health;
			h = E (g_)->health;
			// VR_AGCD_Blast(g.origin + '0 0 8', '0.01 0.01 0');
			qc::VR_AGCD_Blast (E (g_)->origin + glm::vec3 (0.0f, 0.0f, 8.0f),
			                   glm::vec3 (0.00999999978f, 0.00999999978f, 0.0f));
			// vr_agcd_shots = vr_agcd_shots + 1;
			G->vr_agcd_shots = G->vr_agcd_shots + 1.0f;
			// if(vr_agcd_shots <= 3)
			if (G->vr_agcd_shots <= 3.0f)
			{
				// VR_AGT_Print(sprintf("coopdisarm: blast %g: health %g -> %g", vr_agcd_shots, h, g.health));
				qc::VR_AGT_Print (game::Str (
				    QI (bi::sprintf (qstr::coopdisarm_blast_g_health_g_g, G->vr_agcd_shots, h, E (g_)->health).bits ())));
			}
			// vr_agcd_next = time + VR_AGCD_Gap();
			F (OFS_RETURN) = qc::VR_AGCD_Gap ();
			G->vr_agcd_next = G->time + F (OFS_RETURN);
		}
		// return;
		return;
	}
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGCD_Clients ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGCD_Clients ();
}
void VR_AGCD_MapGrunt ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGCD_MapGrunt ().ofs ();
}
void VR_AGCD_Gap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGCD_Gap ();
}
void VR_AGCD_Blast ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGCD_Blast (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGCD_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGCD_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
