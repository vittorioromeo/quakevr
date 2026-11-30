// vr_knockdown_test.cpp -- the game code of QuakeC's vr_knockdown_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_soldier.h"
#include "decls/rogue.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int velocity = 16;
constexpr int enemy = 75;
constexpr int angles_y = 20;
constexpr int vr_kd_until = 1048;
constexpr int health = 48;
} // namespace fld
namespace qb
{
constexpr int nextent = 41;
constexpr int remove = 14;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int isragdoll = 149;
constexpr int vectoyaw = 12;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int canragdoll = 159;
} // namespace qb
} // namespace

namespace qc
{

// vr_knockdown_test.qc:6
void VR_Knockdown_Test (float xMode)
{
	QCPP_ENTERF(9366, 2);
	float t5 = F(86388); // (read before written on a path: the VM's slot)
	float removed, shd, nearest, distance, level, bestDist, d, nearest_77529, two, ternary_77537, ternary_77538, dmg, ternary_77547, ternary_77548, t0, t4;
	int ternary = I(77527); // (read before written on a path: the VM's slot)
	int next, mon, hm, ho, sh, s, aimAt, was2, was, m, down, body, best, x, near_, y, ternary_77535, ternary_77536, ternary_77542;
	glm::vec3 lorg2, lorg, away, short_, dir, v0, v1;
	// if(xMode == 70)
	if (xMode == 70.0f)
	{
		// VR_Buzzsaw_Test(); // a buzzsaw on the nearest ragdoll (its blade cuts ragdolls)
		qc::VR_Buzzsaw_Test();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode >= 40 && xMode < 50)
	if ((xMode >= 40.0f) && (xMode < 50.0f))
	{
		// VR_HitStagger_Test(xMode); // (vr_hitstagger.qc: hits that unbalance)
		qc::VR_HitStagger_Test(xMode);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode >= 50 && xMode < 66)
	t4 = xMode < 66.0f;
	if ((xMode >= 50.0f) && t4)
	{
		// VR_RagImpact_Test(xMode); // (vr_ragimpact.qc: impacts, landing crush, manhandling)
		qc::VR_RagImpact_Test(xMode);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 20)
	if (xMode == 20.0f)
	{
		// float removed = 0;
		removed = 0.0f;
		// entity next = world;
		next = G->world;
		// for(entity mon = nextent(world); mon; mon = next)
		mon = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!mon) break;
			// next = nextent(mon);
			next = QBUILTINI(qb::nextent, mon);
			// if(mon.flags & FL_MONSTER)
			if ((float)((int)E(mon)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// if(mon.vr_shove != world && mon.vr_shove.classname == "vr_shove" && mon.vr_shove.owner == mon)
				t0 = E(mon)->vr_shove != G->world;
				if (QI(t0))
				{
					t4 = QCPP_SEQ(E(E(mon)->vr_shove)->classname, QSTR(53750, "vr_shove"));
				}
				t0 = t0 && t4;
				if (QI(t0))
				{
					t4 = E(E(mon)->vr_shove)->owner == mon;
				}
				if (t0 && t4)
				{
					// remove(mon.vr_shove);
					QBUILTIN(qb::remove, QF(E(mon)->vr_shove));
				}
				// VR_Knockdown_RemoveBody(mon);
				qc::VR_Knockdown_RemoveBody(mon);
				// removed = removed + 1;
				removed = removed + 1.0f;
			}
			// }
			mon = next;
		}
		// dprint(sprintf("knockdown test: %g monsters removed\n", removed));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63776, "knockdown test: %g monsters removed\n"), removed));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 25)
	if (xMode == 25.0f)
	{
		// entity hm = VR_Carry_Held(self, cVR_MainHand);
		hm = qc::VR_Carry_Held(G->self, G->TRUE_);
		// entity ho = VR_Carry_Held(self, cVR_OffHand);
		ho = qc::VR_Carry_Held(G->self, G->cVR_OffHand);
		// hm.classname, hm.health, isragdoll(hm), hm.vr_corpse, hm.origin));
		QBUILTIN(qb::isragdoll, hm);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63777, "shield: player health %g at %v; main %s %g (ragdoll %g corps..."), E(G->self)->health, E(G->self)->origin, QF(E(hm)->classname), E(hm)->health, F(OFS_RETURN), E(hm)->vr_corpse, E(hm)->origin));
		// dprint(sprintf("shield: off %s %g (ragdoll %g corpse %g) held %g at %v\n", ho.classname, ho.health, isragdoll(ho),
		QBUILTIN(qb::isragdoll, ho);
		// ho.vr_corpse, ho != world, ho.origin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63778, "shield: off %s %g (ragdoll %g corpse %g) held %g at %v\n"), QF(E(ho)->classname), E(ho)->health, F(OFS_RETURN), E(ho)->vr_corpse, float(ho != G->world), E(ho)->origin));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode >= 26 && xMode <= 28)
	t4 = xMode <= 28.0f;
	if ((xMode >= 26.0f) && t4)
	{
		// entity sh = world;
		sh = G->world;
		// float shd = 999999;
		shd = 999999.0f;
		// for(entity s = nextent(world); s; s = nextent(s))
		s = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!s) break;
			// if((s.classname == "monster_army" || s.classname == "monster_enforcer") && s.health > 0 &&
			t0 = QCPP_SEQ(E(s)->classname, QSTR(53651, "monster_army"));
			if (!QI(t0))
			{
				t4 = QCPP_SEQ(E(s)->classname, QSTR(53646, "monster_enforcer"));
			}
			t0 = t0 || t4;
			if (QI(t0))
			{
				t4 = E(s)->health > 0.0f;
			}
			t0 = t0 && t4;
			if (QI(t0))
			{
				// !s.vr_knockdown && !VR_TestSkips(s) && vlen(s.origin - self.origin) < shd)
				t4 = !E(s)->vr_knockdown;
			}
			t0 = t0 && t4;
			if (QI(t0))
			{
				t4 = !qc::VR_TestSkips(s);
			}
			t0 = t0 && t4;
			if (QI(t0))
			{
				t4 = qbi::vlen(E(s)->origin - E(G->self)->origin) < shd;
			}
			if (t0 && t4)
			{
				// sh = s;
				sh = s;
				// shd = vlen(s.origin - self.origin);
				shd = qbi::vlen(E(s)->origin - E(G->self)->origin);
			}
			// }
			s = QBUILTINI(qb::nextent, s);
		}
		// if(sh == world)
		if (sh == G->world)
		{
			// dprint("shield: no shooter\n");
			QBUILTIN(qb::dprint, QSTR(63779, "shield: no shooter\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// sh.think = SUB_Null;
		QSETI(sh, fld::think, 419871, G->SUB_Null);
		// sh.nextthink = 0;
		QSETF(sh, fld::nextthink, 419873, 0.0f);
		// sh.velocity = '0 0 0';
		QSETV3(sh, fld::velocity, 419875, glm::vec3(0.0f, 0.0f, 0.0f));
		// sh.enemy = self;
		QSETI(sh, fld::enemy, 419877, G->self);
		// sh.angles_y = vectoyaw(self.origin - sh.origin);
		QBUILTIN(qb::vectoyaw, E(G->self)->origin - E(sh)->origin);
		QSETF(sh, fld::angles_y, 419883, F(OFS_RETURN));
		// entity aimAt = VR_Carry_Held(self, cVR_MainHand);
		aimAt = qc::VR_Carry_Held(G->self, G->TRUE_);
		// if(!isragdoll(aimAt))
		t0 = QBUILTINF(qb::isragdoll, aimAt);
		if (!QI(t0))
		{
			// aimAt = VR_Carry_Held(self, cVR_OffHand);
			aimAt = qc::VR_Carry_Held(G->self, G->cVR_OffHand);
		}
		// if(xMode == 28 && isragdoll(aimAt))
		t0 = xMode == 28.0f;
		if (QI(t0))
		{
			QBUILTIN(qb::isragdoll, aimAt);
		}
		if (t0 && F(OFS_RETURN))
		{
			// entity was2 = self;
			was2 = G->self;
			// self = sh;
			G->self = sh;
			// makevectors(sh.angles);
			QBUILTIN(qb::makevectors, E(sh)->angles);
			// if(sh.classname == "monster_army")
			if (QCPP_SEQ(E(sh)->classname, QSTR(53651, "monster_army")))
			{
				// sh.enemy = aimAt;
				QSETI(sh, fld::enemy, 419910, aimAt);
				// EnemyFireBullets(1, normalize(aimAt.origin - sh.origin), '0 0 0');
				QSETV(OFS_RETURN, qbi::normalize(E(aimAt)->origin - E(sh)->origin));
				qc::EnemyFireBullets(1.0f, QV(OFS_RETURN), glm::vec3(0.0f, 0.0f, 0.0f));
				// sh.enemy = was2;
				QSETI(sh, fld::enemy, 419920, was2);
				// else
				// vector lorg2 = sh.origin + v_forward * 30 + v_right * 8.5 + '0 0 16';
			}
			else
			{
				v0 = E(sh)->origin + (G->v_forward * 30.0f);
				lorg2 = (v0 + (G->v_right * 8.5f)) + glm::vec3(0.0f, 0.0f, 16.0f);
				// LaunchLaser(lorg2, aimAt.origin - lorg2);
				qc::LaunchLaser(lorg2, E(aimAt)->origin - lorg2);
				// self = was2;
			}
			G->self = was2;
		}
		// if(xMode == 27)
		if (xMode == 27.0f)
		{
			// entity was = self;
			was = G->self;
			// self = sh;
			G->self = sh;
			// if(sh.classname == "monster_army") { army_fire(); }
			if (QCPP_SEQ(E(sh)->classname, QSTR(53651, "monster_army")))
			{
				qc::army_fire();
				// else
				// makevectors(sh.angles); // (its laser as enforcer_fire launches it, past its aim cone's wait)
			}
			else
			{
				QBUILTIN(qb::makevectors, E(sh)->angles);
				// vector lorg = sh.origin + v_forward * 30 + v_right * 8.5 + '0 0 16';
				v0 = E(sh)->origin + (G->v_forward * 30.0f);
				lorg = (v0 + (G->v_right * 8.5f)) + glm::vec3(0.0f, 0.0f, 16.0f);
				// LaunchLaser(lorg, VR_AI_Origin(sh.enemy) - sh.origin);
				QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(sh)->enemy))));
				qc::LaunchLaser(lorg, QV(OFS_RETURN) - E(sh)->origin);
				// self = was;
			}
			G->self = was;
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode >= 6 && xMode <= 8)
	t4 = xMode <= 8.0f;
	if ((xMode >= 6.0f) && t4)
	{
		// entity m = VR_Decap_TestTarget(TRUE);
		m = qc::VR_Decap_TestTarget(G->TRUE_);
		// if(xMode == 7)
		if (xMode == 7.0f)
		{
			// m = world;
			m = G->world;
			// float nearest = 999999;
			nearest = 999999.0f;
			// for(entity down = nextent(world); down; down = nextent(down))
			down = QBUILTINI(qb::nextent, G->world);
			for (;;)
			{
				QCPP_LOOP(1);
				if (!down) break;
				// float distance = vlen(down.origin - self.origin);
				distance = qbi::vlen(E(down)->origin - E(G->self)->origin);
				// if(down.vr_knockdown == 1 && down.health > 0 && distance < nearest)
				t0 = E(down)->vr_knockdown == 1.0f && E(down)->health > 0.0f;
				t4 = distance < nearest;
				if (t0 && t4)
				{
					// m = down;
					m = down;
					// nearest = distance;
					nearest = distance;
				}
				// }
				down = QBUILTINI(qb::nextent, down);
			}
		}
		// if(xMode == 7 && m != world)
		if ((xMode == 7.0f) && (m != G->world))
		{
			// setorigin(m, self.origin);
			QBUILTIN(qb::setorigin, m, E(G->self)->origin);
			// m.velocity = '0 0 0';
			QSETV3(m, fld::velocity, 420003, glm::vec3(0.0f, 0.0f, 0.0f));
			// m.vr_kd_until = time + 60;
			QSETF(m, fld::vr_kd_until, 420006, G->time + 60.0f);
		}
		// if(xMode == 8 && m != world)
		if ((xMode == 8.0f) && (m != G->world))
		{
			// m.health = 1;
			QSETF(m, fld::health, 420012, 1.0f);
			// VR_Test_Fire(1, (m.absmin + m.absmax) * 0.5);
			qc::VR_Test_Fire(1.0f, (E(m)->absmin + E(m)->absmax) * 0.5f);
		}
		// for(entity body = nextent(world); body; body = nextent(body))
		body = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!body) break;
			// if((body.flags & FL_MONSTER) && !body.vr_gib)
			t0 = (float)((int)E(body)->flags & (int)G->FL_MONSTER_);
			t4 = t0 != 0.0f;
			if (QI(t4))
			{
				t4 = !E(body)->vr_gib;
			}
			if (t0 && t4)
			{
				// float level = VR_Liquid_Level(body);
				level = qc::VR_Liquid_Level(body);
				// body.classname, body.health, isragdoll(body), body.vr_headless, body.vr_knockdown,
				QBUILTIN(qb::isragdoll, body);
				// level, vr_liquid_type));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63780, "bodycheck: %s health=%g ragdoll=%g headless=%g knocked=%g wa..."), QF(E(body)->classname), E(body)->health, F(OFS_RETURN), E(body)->vr_headless, E(body)->vr_knockdown, level, G->vr_liquid_type));
				// dprint(sprintf("breathcheck: %s breath=%g at=%v\n", body.classname, body.vr_liquid_air - time, body.origin));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63781, "breathcheck: %s breath=%g at=%v\n"), QF(E(body)->classname), E(body)->vr_liquid_air - G->time, E(body)->origin));
			}
			// }
			body = QBUILTINI(qb::nextent, body);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// entity best = world;
	best = G->world;
	// float bestDist = 999999;
	bestDist = 999999.0f;
	// entity x = nextent(world);
	x = QBUILTINI(qb::nextent, G->world);
	// while(x)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!x) break;
		// if((x.flags & FL_MONSTER) && x.health > 0)
		t0 = (float)((int)E(x)->flags & (int)G->FL_MONSTER_);
		t4 = t0 != 0.0f;
		if (QI(t4))
		{
			t4 = E(x)->health > 0.0f;
		}
		if (t0 && t4)
		{
			// float d = vlen(x.origin - self.origin);
			d = qbi::vlen(E(x)->origin - E(G->self)->origin);
			// if(xMode == 5)
			if (xMode == 5.0f)
			{
				// x.vr_knockdown, x.health, isragdoll(x), x.origin));
				QBUILTIN(qb::isragdoll, x);
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63782, "knockdown: %s: state %g, health %g, ragdoll %g, at %v\n"), QF(E(x)->classname), E(x)->vr_knockdown, E(x)->health, F(OFS_RETURN), E(x)->origin));
				// else if(xMode == 1)
			}
			else if (xMode == 1.0f)
			{
				// if(x.vr_knockdown == 1 && !VR_TestSkips(x))
				t0 = E(x)->vr_knockdown == 1.0f;
				if (QI(t0))
				{
					t4 = !qc::VR_TestSkips(x);
				}
				if (t0 && t4)
				{
					// x.vr_kd_until = time;
					QSETF(x, fld::vr_kd_until, 420106, G->time);
				}
				// else if(d < bestDist && !VR_TestSkips(x) &&
			}
			else
			{
				t0 = d < bestDist;
				if (QI(t0))
				{
					t4 = !qc::VR_TestSkips(x);
				}
				t0 = t0 && t4;
				if (QI(t0))
				{
					// ((xMode == 0 || (xMode >= 21 && xMode <= 24)) ? (!x.vr_knockdown && x.vr_kd_chance_h) :
					t4 = xMode == 0.0f;
					if (!QI(t4))
					{
						t5 = (xMode >= 21.0f) && (xMode <= 24.0f);
					}
					if (t4 || t5)
					{
						t5 = E(x)->vr_kd_chance_h;
						ternary = QI((!E(x)->vr_knockdown) && t5);
						// x.vr_knockdown == 1))
					}
					else
					{
						ternary = QI(E(x)->vr_knockdown == 1.0f);
					}
				}
				if (t0 && QF(ternary))
				{
					// best = x;
					best = x;
					// bestDist = d;
					bestDist = d;
				}
				// x = nextent(x);
			}
		}
		x = QBUILTINI(qb::nextent, x);
	}
	// }
	// if(xMode == 1 || xMode == 5)
	if ((xMode == 1.0f) || (xMode == 5.0f))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 10)
	if (xMode == 10.0f)
	{
		// entity near = world;
		near_ = G->world;
		// float nearest = 999999;
		nearest_77529 = 999999.0f;
		// for(entity y = nextent(world); y; y = nextent(y))
		y = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!y) break;
			// if((y.flags & FL_MONSTER) && y.health > 0 && !VR_TestSkips(y) && vlen(y.origin - self.origin) < nearest)
			t0 = (float)((int)E(y)->flags & (int)G->FL_MONSTER_);
			t4 = t0 != 0.0f;
			if (QI(t4))
			{
				t4 = E(y)->health > 0.0f;
			}
			t0 = t0 && t4;
			if (QI(t0))
			{
				t4 = !qc::VR_TestSkips(y);
			}
			t0 = t0 && t4;
			if (QI(t0))
			{
				t4 = qbi::vlen(E(y)->origin - E(G->self)->origin) < nearest_77529;
			}
			if (t0 && t4)
			{
				// near = y;
				near_ = y;
				// nearest = vlen(y.origin - self.origin);
				nearest_77529 = qbi::vlen(E(y)->origin - E(G->self)->origin);
			}
			// }
			y = QBUILTINI(qb::nextent, y);
		}
		// if(near == world)
		if (near_ == G->world)
		{
			// dprint("whynot: no living monster\n");
			QBUILTIN(qb::dprint, QSTR(63783, "whynot: no living monster\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_Knockdown_WhyNot(near);
		qc::VR_Knockdown_WhyNot(near_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(best == world)
	if (best == G->world)
	{
		// dprint("knockdown test: no monster\n");
		QBUILTIN(qb::dprint, QSTR(63784, "knockdown test: no monster\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 21 || xMode == 22)
	if ((xMode == 21.0f) || (xMode == 22.0f))
	{
		// vector away = best.origin - self.origin;
		away = E(best)->origin - E(G->self)->origin;
		// away_z = 0;
		away.z = 0.0f;
		// vr_bash_exhaust_dmg = 0;
		G->vr_bash_exhaust_dmg = 0.0f;
		// vr_bash_exhaust_push = 0;
		G->vr_bash_exhaust_push = 0.0f;
		// float two = xMode == 22;
		two = xMode == 22.0f;
		// if(best.enemy != self)
		if (E(best)->enemy != G->self)
		{
			// best.enemy = self;
			QSETI(best, fld::enemy, 420208, G->self);
		}
		// vr_test_shove_run = max(0, cvar_hget(cvarh_vr_test_shove_run));
		G->vr_test_shove_run = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_test_shove_run));
		// dprint(sprintf("knockdown test: %s shove of %s%s\n", two ? "two-handed" : "one-handed", best.classname,
		if (two != 0.0f)
		{
			ternary_77535 = QSTR(63786, "two-handed");
		}
		else
		{
			ternary_77535 = QSTR(63787, "one-handed");
			// vr_test_shove_run > 0 ? sprintf(", running at %g u/s", vr_test_shove_run) : ""));
		}
		if (G->vr_test_shove_run > 0.0f)
		{
			t0 = QBUILTINF(qb::sprintf, QSTR(63788, ", running at %g u/s"), G->vr_test_shove_run);
			ternary_77536 = QI(t0);
		}
		else
		{
			ternary_77536 = QSTR(53425, "");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63785, "knockdown test: %s shove of %s%s\n"), ternary_77535, QF(E(best)->classname), ternary_77536));
		// VR_Bash_Hit(best, best.origin, normalize(away), QVR_HITKIND_SHOVE, two ? -1 : cVR_MainHand,
		QSETV(OFS_RETURN, qbi::normalize(away));
		v0 = QV(OFS_RETURN);
		if (two != 0.0f)
		{
			ternary_77537 = -1.0f;
		}
		else
		{
			ternary_77537 = G->TRUE_;
			// two ? 1 : VR_BASH_ONE_DAMAGE, VR_Shove_HandsPush(two));
		}
		if (two != 0.0f)
		{
			ternary_77538 = 1.0f;
		}
		else
		{
			ternary_77538 = G->VR_MELEE_POMMEL_SWORD_;
		}
		F(OFS_RETURN) = qc::VR_Shove_HandsPush(two);
		qc::VR_Bash_Hit(best, E(best)->origin, v0, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, ternary_77537, ternary_77538, F(OFS_RETURN));
		// vr_test_shove_run = 0;
		G->vr_test_shove_run = 0.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 23 || xMode == 24)
	t4 = xMode == 24.0f;
	if ((xMode == 23.0f) || t4)
	{
		// if(xMode == 23)
		if (xMode == 23.0f)
		{
			// T_Damage(best, self, self, 30);
			qc::T_Damage(best, G->self, G->self, 30.0f);
			// else
			// vector short = best.origin - normalize(best.origin - self.origin) * 150;
		}
		else
		{
			v0 = E(best)->origin;
			v1 = qbi::normalize(E(best)->origin - E(G->self)->origin) * 150.0f;
			short_ = v0 - v1;
			// short_z = best.absmin_z + 2;
			short_.z = E(best)->absmin.z + 2.0f;
			// VR_Test_Fire(2, short);
			qc::VR_Test_Fire(2.0f, short_);
			// xMode == 23 ? "hit for 30" : "a grenade fired near it", best.vr_knockdown, isragdoll(best), best.health,
		}
		if (xMode == 23.0f)
		{
			ternary_77542 = QSTR(63790, "hit for 30");
		}
		else
		{
			ternary_77542 = QSTR(63791, "a grenade fired near it");
		}
		QBUILTIN(qb::isragdoll, best);
		// best.solid));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63789, "knockdown test: %s %s: state %g, ragdoll %g, health %g, soli..."), QF(E(best)->classname), ternary_77542, E(best)->vr_knockdown, F(OFS_RETURN), E(best)->health, E(best)->solid));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 0)
	if (xMode == 0.0f)
	{
		// if(!(canragdoll(best)) || !VR_Knockdown_MakeRoom(best))
		if (!QBUILTINF(qb::canragdoll, best) || !qc::VR_Knockdown_MakeRoom(best))
		{
			// dprint(sprintf("knockdown test: %s cannot be knocked down\n", best.classname));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63792, "knockdown test: %s cannot be knocked down\n"), QF(E(best)->classname)));
			// return;
			QCPP_LEAVE(); return;
		}
		// vector dir = normalize(best.origin - self.origin);
		dir = qbi::normalize(E(best)->origin - E(G->self)->origin);
		// dir_z = 0;
		dir.z = 0.0f;
		// best.velocity = normalize(dir) * 220 + '0 0 120';
		v0 = qbi::normalize(dir) * 220.0f;
		QSETV3(best, fld::velocity, 420331, v0 + glm::vec3(0.0f, 0.0f, 120.0f));
		// dprint(sprintf("knockdown test: %s down: %g\n", best.classname, VR_Knockdown_Start(best)));
		F(OFS_RETURN) = qc::VR_Knockdown_Start(best);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63793, "knockdown test: %s down: %g\n"), QF(E(best)->classname), F(OFS_RETURN)));
		// return;
		QCPP_LEAVE(); return;
	}
	// float dmg = xMode == 2 ? 5 : (xMode == 3 ? best.health : best.health + 200);
	if (xMode == 2.0f)
	{
		ternary_77547 = 5.0f;
	}
	else
	{
		if (xMode == 3.0f)
		{
			ternary_77548 = E(best)->health;
		}
		else
		{
			ternary_77548 = E(best)->health + 200.0f;
		}
		ternary_77547 = ternary_77548;
	}
	dmg = ternary_77547;
	// dprint(sprintf("knockdown test: %s hit for %g\n", best.classname, dmg));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63794, "knockdown test: %s hit for %g\n"), QF(E(best)->classname), dmg));
	// T_Damage(best, self, self, dmg);
	qc::T_Damage(best, G->self, G->self, dmg);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Knockdown_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_Test (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
