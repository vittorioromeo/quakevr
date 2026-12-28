// vr_portal_ai_test.cpp -- the game code of QuakeC's vr_portal_ai_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/honey.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_shambler.h"
#include "decls/weapons.h"
#include "gview/vr_portal_ai_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int mangle_y = 498;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AI_TestFrame = 575;
constexpr int SUB_Null = 879;
constexpr int Wiz_FastFire = 6184;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm portal_ai_blocker {53536}; // "portal_ai_blocker"
constexpr game::StrImm portalaitest_blocker_g_at_v_nl {53543}; // "portalaitest: blocker=%g at=%v\n"
constexpr game::StrImm portalaitest_found_g_enemy_player_g {53534}; // "portalaitest: found=%g enemy_player=%g physical=%g pvs=%g..."
constexpr game::StrImm portalaitest_health_g_projectiles_g {53535}; // "portalaitest: health=%g projectiles=%g pending=%g moved=%..."
constexpr game::StrImm portalaitest_monster_s_origin_v_eye {53530}; // "portalaitest: monster=%s origin=%v eye=%v eligible_weapon..."
constexpr game::StrImm portalaitest_muzzle_clear_g_edge_clear {53544}; // "portalaitest: muzzle_clear=%g edge_clear=%g\n"
constexpr game::StrImm portalaitest_no_monster_nl {53529}; // "portalaitest: no monster\n"
constexpr game::StrImm portalaitest_rotated_destination_nl {53557}; // "portalaitest: rotated destination\n"
constexpr game::StrImm progs_w_spike_mdl {53531}; // "progs/w_spike.mdl"
constexpr game::StrImm trigger_teleport {53551}; // "trigger_teleport"
constexpr game::StrImm vr_portals_ai_test {52797}; // "vr_portals_ai_test"
constexpr game::StrImm wizard_wattack_wav {53532}; // "wizard/wattack.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_portal_ai_test.qc:8
void VR_AI_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_TestFrame);
	float t1 = F (77523); // (read before written on a path: the VM's slot)
	float ask, nearest, distance, ternary, ternary_77505, pvs, physical, found, projectiles, pending, t0;
	int player, m, e, blocker, block, trigger, destination;
	glm::vec3 point, v0, v1;
	ask = qbi::cvar_hget (G->cvarh_vr_portals_ai_test);
	if (((ask <= 0.0f) || G->deathmatch) || G->coop)
	{
		return;
	}
	bi::cvar_set (qstr::vr_portals_ai_test, qstr::n0);
	player = G->self.ofs ();
	if (ask == 1.0f)
	{
		G->vr_ai_test_monster = G->world;
		nearest = 10000.0f;
		m = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!(m != G->world.ofs ()))
				break;
			t0 = !(float)((int)E (m)->flags & (int)qk::FL_MONSTER);
			if (!QI (t0))
			{
				t1 = E (m)->health <= 0.0f;
			}
			if (t0 || t1)
			{
			}
			else
			{
				distance = qbi::vlen (E (m)->origin - glm::vec3 (544.0f, 1320.0f, 24.0f));
				if (distance < nearest)
				{
					nearest = distance;
					G->vr_ai_test_monster = Ent (m);
				}
			}
			m = bi::nextent (Ent (m)).ofs ();
		}
		G->vr_ai_test_player = Ent (player);
		if (G->vr_ai_test_monster == G->world)
		{
			bi::bprint (qstr::portalaitest_no_monster_nl);
			return;
		}
		G->vr_ai_test_origin = E (G->vr_ai_test_monster)->origin;
		if (E (player)->origin.y >= G->vr_ai_test_origin.y)
		{
			ternary = 90.0f;
		}
		else
		{
			ternary = 270.0f;
		}
		G->vr_ai_test_yaw = ternary;
		// bprint(sprintf("portalaitest: monster=%s origin=%v eye=%v eligible_weapon=%g\n", vr_ai_test_monster.classname, vr_ai_test_monster.origin, vr_ai_test_monster.vie
		bi::bprint (bi::sprintf (qstr::portalaitest_monster_s_origin_v_eye,
		                         E (G->vr_ai_test_monster)->classname.bits (),
		                         E (G->vr_ai_test_monster)->origin,
		                         E (G->vr_ai_test_monster)->view_ofs,
		                         float (E (G->vr_ai_test_monster)->th_missile != game::Fn (fnum::SUB_Null))));
		Ent (player).set (&qfields::health, 1000.0f);
		bi::precache_model (qstr::progs_w_spike_mdl);
		bi::precache_sound (qstr::wizard_wattack_wav);
	}
	if (G->vr_ai_test_monster == G->world)
	{
		return;
	}
	G->self = G->vr_ai_test_monster;
	t0 = (ask == 1.0f) || (ask == 7.0f);
	t1 = ask == 16.0f;
	if (t0 || t1)
	{
		game::self ().set (&qfields::enemy, G->world);
		game::self ().set (&qfields::vr_ai_target, G->world);
		game::self ().set (&qfields::vr_ai_gate, 0.0f);
		if (ask == 16.0f)
		{
			t0 = bi::anglemod (G->vr_ai_test_yaw + 180.0f);
			ternary_77505 = t0;
		}
		else
		{
			ternary_77505 = G->vr_ai_test_yaw;
		}
		QSETF (G->self, fld::angles_y, 86094, ternary_77505);
		G->sight_entity = G->world;
		G->sight_entity_time = -100.0f;
		bi::checkclient ();
		pvs = I (OFS_RETURN) != G->world.ofs ();
		v0 = E (G->self)->origin + E (G->self)->view_ofs;
		physical = qc::point_visible (game::self (), v0, E (player)->origin + E (player)->view_ofs);
		found = qc::FindTarget ();
		t0 = E (G->self)->enemy.ofs () == player;
		t1 = qc::range (game::self (), Ent (player));
		QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (player)));
		bi::bprint (bi::sprintf (qstr::portalaitest_found_g_enemy_player_g,
		                         found,
		                         t0,
		                         physical,
		                         pvs,
		                         E (G->self)->vr_ai_gate,
		                         t1,
		                         QV (OFS_RETURN)));
		game::self ().set (&qfields::think, game::Fn (fnum::SUB_Null));
		game::self ().set (&qfields::nextthink, -1.0f);
	}
	else if (ask == 2.0f)
	{
		bi::makevectors (E (G->self)->angles);
		qc::EnemyFireBullets (1.0f, G->v_forward, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	else if (ask == 3.0f)
	{
		qc::enforcer_fire (game::self ());
	}
	else if (ask == 4.0f)
	{
		qc::CastLightning ();
	}
	else if (ask == 5.0f)
	{
		qc::Wiz_StartFast (game::self ());
	}
	else if (ask == 6.0f)
	{
		projectiles = 0.0f;
		pending = 0.0f;
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!(e != G->world.ofs ()))
				break;
			if (E (e)->owner != G->self)
			{
			}
			else
			{
				t0 = E (e)->movetype == qk::MOVETYPE_FLYMISSILE;
				if (!QI (t0))
				{
					t1 = E (e)->movetype == qk::MOVETYPE_BOUNCE;
				}
				if (t0 || t1)
				{
					projectiles = projectiles + 1.0f;
				}
				if (E (e)->think == game::Fn (fnum::Wiz_FastFire))
				{
					pending = pending + 1.0f;
				}
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		bi::bprint (bi::sprintf (qstr::portalaitest_health_g_projectiles_g,
		                         E (player)->health,
		                         projectiles,
		                         pending,
		                         qbi::vlen (E (G->self)->origin - G->vr_ai_test_origin),
		                         float (E (G->self)->enemy.ofs () == player),
		                         E (G->self)->vr_ai_gate));
	}
	else
	{
		t1 = ask == 9.0f;
		if ((ask == 8.0f) || t1)
		{
			blocker = bi::spawn ().ofs ();
			Ent (blocker).set (&qfields::classname, qstr::portal_ai_blocker);
			Ent (blocker).set (&qfields::solid, qk::SOLID_BBOX);
			Ent (blocker).set (&qfields::movetype, qk::MOVETYPE_NONE);
			bi::setsize (Ent (blocker), glm::vec3 (-12.0f, -12.0f, -12.0f), glm::vec3 (12.0f, 12.0f, 12.0f));
			if (ask == 8.0f)
			{
				v0 = E (G->self)->origin + E (G->self)->view_ofs;
				QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (player)));
				v1 = (QV (OFS_RETURN) + E (player)->view_ofs) - E (G->self)->origin;
				v1 = qbi::normalize (v1 - E (G->self)->view_ofs) * 32.0f;
				point = v0 + v1;
			}
			else
			{
				v0 = E (player)->origin + E (player)->view_ofs;
				v1 = qbi::normalize (E (player)->origin - E (G->self)->origin) * 32.0f;
				point = v0 - v1;
			}
			bi::setorigin (Ent (blocker), point);
			bi::bprint (bi::sprintf (qstr::portalaitest_blocker_g_at_v_nl, ask, point));
		}
		else
		{
			if (ask == 10.0f)
			{
				block = bi::find (G->world, fld::classname, qstr::portal_ai_blocker).ofs ();
				for (;;)
				{
					frame.loop ();
					if (!(block != G->world.ofs ()))
						goto s86347;
					bi::remove (Ent (block));
					block = bi::find (G->world, fld::classname, qstr::portal_ai_blocker).ofs ();
				}
			}
			if (ask == 11.0f)
			{
				t0 = qc::VR_AI_ShotReady (game::self (), E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
				bi::bprint (bi::sprintf (qstr::portalaitest_muzzle_clear_g_edge_clear,
				                         t0,
				                         qc::VR_AI_ShotReady (game::self (),
				                                              E (G->self)->origin + glm::vec3 (128.0f, 0.0f, 16.0f))));
			}
			else if (ask == 12.0f)
			{
				game::self ().set (&qfields::think, E (G->self)->th_run);
				game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
			}
			else
			{
				if (ask == 18.0f)
				{
					trigger = bi::find (G->world, fld::classname, qstr::trigger_teleport).ofs ();
					for (;;)
					{
						frame.loop ();
						if (!(trigger != G->world.ofs ()))
							goto s86347;
						t0 = E (trigger)->absmin.x > 544.0f;
						if (!QI (t0))
						{
							t1 = E (trigger)->absmax.x < 544.0f;
						}
						t0 = t0 || t1;
						if (!QI (t0))
						{
							t1 = E (trigger)->absmin.y > 1384.0f;
						}
						t0 = t0 || t1;
						if (!QI (t0))
						{
							t1 = E (trigger)->absmax.y < 1384.0f;
						}
						if (t0 || t1)
						{
						}
						else
						{
							destination = bi::find (G->world, fld::targetname, E (trigger)->target).ofs ();
							bi::setorigin (Ent (destination), glm::vec3 (400.0f, 400.0f, 28.0f));
							QSETF (destination, fld::mangle_y, 86329, 180.0f);
							bi::bprint (qstr::portalaitest_rotated_destination_nl);
							goto s86347;
						}
						trigger = bi::find (Ent (trigger), fld::classname, qstr::trigger_teleport).ofs ();
					}
				}
				if (ask == 13.0f)
				{
					game::self ().set (&qfields::think, game::Fn (fnum::SUB_Null));
					game::self ().set (&qfields::nextthink, -1.0f);
				}
			}
		}
	}
s86347:
	G->self = Ent (player);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
