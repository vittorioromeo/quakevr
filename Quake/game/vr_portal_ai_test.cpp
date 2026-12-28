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
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int mangle_y = 498;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AI_TestFrame = 575;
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
	// float ask = cvar_hget(cvarh_vr_portals_ai_test);
	ask = qbi::cvar_hget (G->cvarh_vr_portals_ai_test);
	// if(ask <= 0 || deathmatch || coop) { return; }
	if (((ask <= 0.0f) || G->deathmatch) || G->coop)
	{
		return;
	}
	// cvar_set("vr_portals_ai_test", "0");
	bi::cvar_set (qstr::vr_portals_ai_test, qstr::n0);
	// entity player = self;
	player = G->self.ofs ();
	// if(ask == 1)
	if (ask == 1.0f)
	{
		// vr_ai_test_monster = world;
		G->vr_ai_test_monster = G->world;
		// float nearest = 10000;
		nearest = 10000.0f;
		// for(entity m = nextent(world); m != world; m = nextent(m))
		m = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!(m != G->world.ofs ()))
				break;
			// if(!(m.flags & FL_MONSTER) || m.health <= 0) { continue; }
			t0 = !(float)((int)E (m)->flags & (int)qk::FL_MONSTER);
			if (!QI (t0))
			{
				t1 = E (m)->health <= 0.0f;
			}
			if (t0 || t1)
			{
				// float distance = vlen(m.origin - '544 1320 24');
			}
			else
			{
				distance = qbi::vlen (E (m)->origin - glm::vec3 (544.0f, 1320.0f, 24.0f));
				// if(distance < nearest) { nearest = distance; vr_ai_test_monster = m; }
				if (distance < nearest)
				{
					nearest = distance;
					G->vr_ai_test_monster = Ent (m);
				}
				// }
			}
			m = bi::nextent (Ent (m)).ofs ();
		}
		// vr_ai_test_player = player;
		G->vr_ai_test_player = Ent (player);
		// if(vr_ai_test_monster == world) { bprint("portalaitest: no monster\n"); return; }
		if (G->vr_ai_test_monster == G->world)
		{
			bi::bprint (qstr::portalaitest_no_monster_nl);
			return;
		}
		// vr_ai_test_origin = vr_ai_test_monster.origin;
		G->vr_ai_test_origin = E (G->vr_ai_test_monster)->origin;
		// vr_ai_test_yaw = player.origin_y >= vr_ai_test_origin_y ? 90 : 270;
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
		                         float (E (G->vr_ai_test_monster)->th_missile != G->SUB_Null)));
		// player.health = 1000;
		Ent (player).set (&qfields::health, 1000.0f);
		// precache_model("progs/w_spike.mdl");
		bi::precache_model (qstr::progs_w_spike_mdl);
		// precache_sound("wizard/wattack.wav");
		bi::precache_sound (qstr::wizard_wattack_wav);
	}
	// if(vr_ai_test_monster == world) { return; }
	if (G->vr_ai_test_monster == G->world)
	{
		return;
	}
	// self = vr_ai_test_monster;
	G->self = G->vr_ai_test_monster;
	// if(ask == 1 || ask == 7 || ask == 16)
	t0 = (ask == 1.0f) || (ask == 7.0f);
	t1 = ask == 16.0f;
	if (t0 || t1)
	{
		// self.enemy = world; self.vr_ai_target = world; self.vr_ai_gate = 0;
		game::self ().set (&qfields::enemy, G->world);
		game::self ().set (&qfields::vr_ai_target, G->world);
		game::self ().set (&qfields::vr_ai_gate, 0.0f);
		// self.angles_y = ask == 16 ? anglemod(vr_ai_test_yaw + 180) : vr_ai_test_yaw;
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
		// sight_entity = world; sight_entity_time = -100;
		G->sight_entity = G->world;
		G->sight_entity_time = -100.0f;
		// float pvs = checkclient() != world;
		bi::checkclient ();
		pvs = I (OFS_RETURN) != G->world.ofs ();
		// float physical = point_visible(self.origin + self.view_ofs, player.origin + player.view_ofs);
		v0 = E (G->self)->origin + E (G->self)->view_ofs;
		physical = qc::point_visible (game::self (), v0, E (player)->origin + E (player)->view_ofs);
		// float found = FindTarget();
		found = qc::FindTarget ();
		// found, self.enemy == player, physical, pvs, self.vr_ai_gate, range(player), VR_AI_Origin(player)));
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
		// self.think = SUB_Null; self.nextthink = -1;
		game::self ().set (&qfields::think, G->SUB_Null);
		game::self ().set (&qfields::nextthink, -1.0f);
		// else if(ask == 2) { makevectors(self.angles); EnemyFireBullets(1, v_forward, '0 0 0'); }
	}
	else if (ask == 2.0f)
	{
		bi::makevectors (E (G->self)->angles);
		qc::EnemyFireBullets (1.0f, G->v_forward, glm::vec3 (0.0f, 0.0f, 0.0f));
		// else if(ask == 3) { enforcer_fire(); }
	}
	else if (ask == 3.0f)
	{
		qc::enforcer_fire (game::self ());
		// else if(ask == 4) { CastLightning(); }
	}
	else if (ask == 4.0f)
	{
		qc::CastLightning ();
		// else if(ask == 5) { Wiz_StartFast(); }
	}
	else if (ask == 5.0f)
	{
		qc::Wiz_StartFast (game::self ());
		// else if(ask == 6)
	}
	else if (ask == 6.0f)
	{
		// float projectiles = 0, pending = 0;
		projectiles = 0.0f;
		pending = 0.0f;
		// for(entity e = nextent(world); e != world; e = nextent(e))
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!(e != G->world.ofs ()))
				break;
			// if(e.owner != self) { continue; }
			if (E (e)->owner != G->self)
			{
				// if(e.movetype == MOVETYPE_FLYMISSILE || e.movetype == MOVETYPE_BOUNCE) { projectiles++; }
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
				// if(e.think == Wiz_FastFire) { pending++; }
				if (E (e)->think == G->Wiz_FastFire)
				{
					pending = pending + 1.0f;
				}
				// }
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		// player.health, projectiles, pending, vlen(self.origin - vr_ai_test_origin), self.enemy == player, self.vr_ai_gate));
		bi::bprint (bi::sprintf (qstr::portalaitest_health_g_projectiles_g,
		                         E (player)->health,
		                         projectiles,
		                         pending,
		                         qbi::vlen (E (G->self)->origin - G->vr_ai_test_origin),
		                         float (E (G->self)->enemy.ofs () == player),
		                         E (G->self)->vr_ai_gate));
		// else if(ask == 8 || ask == 9)
	}
	else
	{
		t1 = ask == 9.0f;
		if ((ask == 8.0f) || t1)
		{
			// entity blocker = spawn(); blocker.classname = "portal_ai_blocker";
			blocker = bi::spawn ().ofs ();
			Ent (blocker).set (&qfields::classname, qstr::portal_ai_blocker);
			// blocker.solid = SOLID_BBOX; blocker.movetype = MOVETYPE_NONE;
			Ent (blocker).set (&qfields::solid, qk::SOLID_BBOX);
			Ent (blocker).set (&qfields::movetype, 0.0f);
			// setsize(blocker, '-12 -12 -12', '12 12 12');
			bi::setsize (Ent (blocker), glm::vec3 (-12.0f, -12.0f, -12.0f), glm::vec3 (12.0f, 12.0f, 12.0f));
			// if(ask == 8)
			if (ask == 8.0f)
			{
				// point = self.origin + self.view_ofs + normalize(VR_AI_Origin(player) + player.view_ofs - self.origin - self.view_ofs) * 32;
				v0 = E (G->self)->origin + E (G->self)->view_ofs;
				QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (player)));
				v1 = (QV (OFS_RETURN) + E (player)->view_ofs) - E (G->self)->origin;
				v1 = qbi::normalize (v1 - E (G->self)->view_ofs) * 32.0f;
				point = v0 + v1;
				// else
				// point = player.origin + player.view_ofs - normalize(player.origin - self.origin) * 32;
			}
			else
			{
				v0 = E (player)->origin + E (player)->view_ofs;
				v1 = qbi::normalize (E (player)->origin - E (G->self)->origin) * 32.0f;
				point = v0 - v1;
				// setorigin(blocker, point);
			}
			bi::setorigin (Ent (blocker), point);
			// bprint(sprintf("portalaitest: blocker=%g at=%v\n", ask, point));
			bi::bprint (bi::sprintf (qstr::portalaitest_blocker_g_at_v_nl, ask, point));
			// else if(ask == 10)
		}
		else
		{
			if (ask == 10.0f)
			{
				// for(entity block = find(world, classname, "portal_ai_blocker"); block != world;
				block = bi::find (G->world, fld::classname, qstr::portal_ai_blocker).ofs ();
				for (;;)
				{
					frame.loop ();
					if (!(block != G->world.ofs ()))
						goto s86347;
					// block = find(world, classname, "portal_ai_blocker")) { remove(block); }
					bi::remove (Ent (block));
					block = bi::find (G->world, fld::classname, qstr::portal_ai_blocker).ofs ();
				}
			}
			// else if(ask == 11)
			if (ask == 11.0f)
			{
				// bprint(sprintf("portalaitest: muzzle_clear=%g edge_clear=%g\n", VR_AI_ShotReady(self.origin + '0 0 16'),
				// VR_AI_ShotReady(self.origin + '128 0 16')));
				t0 = qc::VR_AI_ShotReady (game::self (), E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
				bi::bprint (bi::sprintf (qstr::portalaitest_muzzle_clear_g_edge_clear,
				                         t0,
				                         qc::VR_AI_ShotReady (game::self (),
				                                              E (G->self)->origin + glm::vec3 (128.0f, 0.0f, 16.0f))));
				// else if(ask == 12)
			}
			else if (ask == 12.0f)
			{
				// self.think = self.th_run; self.nextthink = time + 0.1;
				game::self ().set (&qfields::think, E (G->self)->th_run);
				game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
				// else if(ask == 18)
			}
			else
			{
				if (ask == 18.0f)
				{
					// for(entity trigger = find(world, classname, "trigger_teleport"); trigger != world;
					trigger = bi::find (G->world, fld::classname, qstr::trigger_teleport).ofs ();
					for (;;)
					{
						frame.loop ();
						if (!(trigger != G->world.ofs ()))
							goto s86347;
						// if(trigger.absmin_x > 544 || trigger.absmax_x < 544 ||
						t0 = E (trigger)->absmin.x > 544.0f;
						if (!QI (t0))
						{
							t1 = E (trigger)->absmax.x < 544.0f;
						}
						t0 = t0 || t1;
						if (!QI (t0))
						{
							// trigger.absmin_y > 1384 || trigger.absmax_y < 1384) { continue; }
							t1 = E (trigger)->absmin.y > 1384.0f;
						}
						t0 = t0 || t1;
						if (!QI (t0))
						{
							t1 = E (trigger)->absmax.y < 1384.0f;
						}
						if (t0 || t1)
						{
							// entity destination = find(world, targetname, trigger.target);
						}
						else
						{
							destination = bi::find (G->world, fld::targetname, E (trigger)->target).ofs ();
							// setorigin(destination, '400 400 28'); destination.mangle_y = 180;
							bi::setorigin (Ent (destination), glm::vec3 (400.0f, 400.0f, 28.0f));
							QSETF (destination, fld::mangle_y, 86329, 180.0f);
							// bprint("portalaitest: rotated destination\n"); break;
							bi::bprint (qstr::portalaitest_rotated_destination_nl);
							goto s86347;
							// }
						}
						trigger = bi::find (Ent (trigger), fld::classname, qstr::trigger_teleport).ofs ();
					}
				}
				// else if(ask == 13) { self.think = SUB_Null; self.nextthink = -1; }
				if (ask == 13.0f)
				{
					game::self ().set (&qfields::think, G->SUB_Null);
					game::self ().set (&qfields::nextthink, -1.0f);
				}
				// self = player;
			}
		}
	}
s86347:
	G->self = Ent (player);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AI_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AI_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
