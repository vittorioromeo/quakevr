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
#include "gview/vr_knockdown_test.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Knockdown_Test = 9366;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_grenade_fired_near_it {63791}; // "a grenade fired near it"
constexpr game::StrImm bodycheck_s_health_g_ragdoll_g {63780}; // "bodycheck: %s health=%g ragdoll=%g headless=%g knocked=%g..."
constexpr game::StrImm breathcheck_s_breath_g_at_v {63781}; // "breathcheck: %s breath=%g at=%v\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hit_for_30 {63790}; // "hit for 30"
constexpr game::StrImm knockdown_s_state_g_health_g {63782}; // "knockdown: %s: state %g, health %g, ragdoll %g, at %v\n"
constexpr game::StrImm knockdown_test_g_monsters_removed_nl {63776}; // "knockdown test: %g monsters removed\n"
constexpr game::StrImm knockdown_test_no_monster_nl {63784}; // "knockdown test: no monster\n"
constexpr game::StrImm knockdown_test_s_cannot_be_knocked {63792}; // "knockdown test: %s cannot be knocked down\n"
constexpr game::StrImm knockdown_test_s_down_g_nl {63793}; // "knockdown test: %s down: %g\n"
constexpr game::StrImm knockdown_test_s_hit_for_g {63794}; // "knockdown test: %s hit for %g\n"
constexpr game::StrImm knockdown_test_s_s_state_g {63789}; // "knockdown test: %s %s: state %g, ragdoll %g, health %g, s..."
constexpr game::StrImm knockdown_test_s_shove_of_s {63785}; // "knockdown test: %s shove of %s%s\n"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm one_handed {63787}; // "one-handed"
constexpr game::StrImm running_at_g_u_s {63788}; // ", running at %g u/s"
constexpr game::StrImm shield_no_shooter_nl {63779}; // "shield: no shooter\n"
constexpr game::StrImm shield_off_s_g_ragdoll_g {63778}; // "shield: off %s %g (ragdoll %g corpse %g) held %g at %v\n"
constexpr game::StrImm shield_player_health_g_at_v {63777}; // "shield: player health %g at %v; main %s %g (ragdoll %g co..."
constexpr game::StrImm two_handed {63786}; // "two-handed"
constexpr game::StrImm vr_shove {53750}; // "vr_shove"
constexpr game::StrImm whynot_no_living_monster_nl {63783}; // "whynot: no living monster\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_knockdown_test.qc:6
void VR_Knockdown_Test (float xMode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Test);
	float t5 = F (86388); // (read before written on a path: the VM's slot)
	float removed, shd, nearest, distance, level, bestDist, d, nearest_77529, two, ternary_77537, ternary_77538, dmg,
	    ternary_77547, ternary_77548, t0, t4;
	int ternary = I (77527); // (read before written on a path: the VM's slot)
	int next, mon, hm, ho, sh, s, aimAt, was2, m, down, body, best, x, near_, y, ternary_77535, ternary_77536,
	    ternary_77542;
	glm::vec3 lorg2, lorg, away, short_, dir, v0, v1;
	// if(xMode == 70)
	if (xMode == 70.0f)
	{
		// VR_Buzzsaw_Test(); // a buzzsaw on the nearest ragdoll (its blade cuts ragdolls)
		qc::VR_Buzzsaw_Test ();
		// return;
		return;
	}
	// if(xMode >= 40 && xMode < 50)
	if ((xMode >= 40.0f) && (xMode < 50.0f))
	{
		// VR_HitStagger_Test(xMode); // (vr_hitstagger.qc: hits that unbalance)
		qc::VR_HitStagger_Test (xMode);
		// return;
		return;
	}
	// if(xMode >= 50 && xMode < 66)
	t4 = xMode < 66.0f;
	if ((xMode >= 50.0f) && t4)
	{
		// VR_RagImpact_Test(xMode); // (vr_ragimpact.qc: impacts, landing crush, manhandling)
		qc::VR_RagImpact_Test (xMode);
		// return;
		return;
	}
	// if(xMode == 20)
	if (xMode == 20.0f)
	{
		// float removed = 0;
		removed = 0.0f;
		// entity next = world;
		next = G->world.ofs ();
		// for(entity mon = nextent(world); mon; mon = next)
		mon = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!mon)
				break;
			// next = nextent(mon);
			next = bi::nextent (Ent (mon)).ofs ();
			// if(mon.flags & FL_MONSTER)
			if ((float)((int)E (mon)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// if(mon.vr_shove != world && mon.vr_shove.classname == "vr_shove" && mon.vr_shove.owner == mon)
				t0 = E (mon)->vr_shove != G->world;
				if (QI (t0))
				{
					t4 = QCPP_SEQ (E (E (mon)->vr_shove)->classname, qstr::vr_shove);
				}
				t0 = t0 && t4;
				if (QI (t0))
				{
					t4 = E (E (mon)->vr_shove)->owner.ofs () == mon;
				}
				if (t0 && t4)
				{
					// remove(mon.vr_shove);
					bi::remove (E (mon)->vr_shove);
				}
				// VR_Knockdown_RemoveBody(mon);
				qc::VR_Knockdown_RemoveBody (Ent (mon));
				// removed = removed + 1;
				removed = removed + 1.0f;
			}
			// }
			mon = next;
		}
		// dprint(sprintf("knockdown test: %g monsters removed\n", removed));
		bi::dprint (bi::sprintf (qstr::knockdown_test_g_monsters_removed_nl, removed));
		// return;
		return;
	}
	// if(xMode == 25)
	if (xMode == 25.0f)
	{
		// entity hm = VR_Carry_Held(self, cVR_MainHand);
		hm = qc::VR_Carry_Held (G->self, G->TRUE_).ofs ();
		// entity ho = VR_Carry_Held(self, cVR_OffHand);
		ho = qc::VR_Carry_Held (G->self, G->cVR_OffHand).ofs ();
		// hm.classname, hm.health, isragdoll(hm), hm.vr_corpse, hm.origin));
		bi::isragdoll (Ent (hm));
		bi::dprint (bi::sprintf (qstr::shield_player_health_g_at_v,
		                         E (G->self)->health,
		                         E (G->self)->origin,
		                         E (hm)->classname.bits (),
		                         E (hm)->health,
		                         F (OFS_RETURN),
		                         E (hm)->vr_corpse,
		                         E (hm)->origin));
		// dprint(sprintf("shield: off %s %g (ragdoll %g corpse %g) held %g at %v\n", ho.classname, ho.health, isragdoll(ho),
		bi::isragdoll (Ent (ho));
		// ho.vr_corpse, ho != world, ho.origin));
		bi::dprint (bi::sprintf (qstr::shield_off_s_g_ragdoll_g,
		                         E (ho)->classname.bits (),
		                         E (ho)->health,
		                         F (OFS_RETURN),
		                         E (ho)->vr_corpse,
		                         float (ho != G->world.ofs ()),
		                         E (ho)->origin));
		// return;
		return;
	}
	// if(xMode >= 26 && xMode <= 28)
	t4 = xMode <= 28.0f;
	if ((xMode >= 26.0f) && t4)
	{
		// entity sh = world;
		sh = G->world.ofs ();
		// float shd = 999999;
		shd = 999999.0f;
		// for(entity s = nextent(world); s; s = nextent(s))
		s = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!s)
				break;
			// if((s.classname == "monster_army" || s.classname == "monster_enforcer") && s.health > 0 &&
			t0 = QCPP_SEQ (E (s)->classname, qstr::monster_army);
			if (!QI (t0))
			{
				t4 = QCPP_SEQ (E (s)->classname, qstr::monster_enforcer);
			}
			t0 = t0 || t4;
			if (QI (t0))
			{
				t4 = E (s)->health > 0.0f;
			}
			t0 = t0 && t4;
			if (QI (t0))
			{
				// !s.vr_knockdown && !VR_TestSkips(s) && vlen(s.origin - self.origin) < shd)
				t4 = !E (s)->vr_knockdown;
			}
			t0 = t0 && t4;
			if (QI (t0))
			{
				t4 = !qc::VR_TestSkips (Ent (s));
			}
			t0 = t0 && t4;
			if (QI (t0))
			{
				t4 = qbi::vlen (E (s)->origin - E (G->self)->origin) < shd;
			}
			if (t0 && t4)
			{
				// sh = s;
				sh = s;
				// shd = vlen(s.origin - self.origin);
				shd = qbi::vlen (E (s)->origin - E (G->self)->origin);
			}
			// }
			s = bi::nextent (Ent (s)).ofs ();
		}
		// if(sh == world)
		if (sh == G->world.ofs ())
		{
			// dprint("shield: no shooter\n");
			bi::dprint (qstr::shield_no_shooter_nl);
			// return;
			return;
		}
		// sh.think = SUB_Null;
		Ent (sh).set (&qfields::think, G->SUB_Null);
		// sh.nextthink = 0;
		Ent (sh).set (&qfields::nextthink, 0.0f);
		// sh.velocity = '0 0 0';
		Ent (sh).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// sh.enemy = self;
		Ent (sh).set (&qfields::enemy, G->self);
		// sh.angles_y = vectoyaw(self.origin - sh.origin);
		bi::vectoyaw (E (G->self)->origin - E (sh)->origin);
		QSETF (sh, fld::angles_y, 419883, F (OFS_RETURN));
		// entity aimAt = VR_Carry_Held(self, cVR_MainHand);
		aimAt = qc::VR_Carry_Held (G->self, G->TRUE_).ofs ();
		// if(!isragdoll(aimAt))
		t0 = bi::isragdoll (Ent (aimAt));
		if (!QI (t0))
		{
			// aimAt = VR_Carry_Held(self, cVR_OffHand);
			aimAt = qc::VR_Carry_Held (G->self, G->cVR_OffHand).ofs ();
		}
		// if(xMode == 28 && isragdoll(aimAt))
		t0 = xMode == 28.0f;
		if (QI (t0))
		{
			bi::isragdoll (Ent (aimAt));
		}
		if (t0 && F (OFS_RETURN))
		{
			// entity was2 = self;
			was2 = G->self.ofs ();
			// self = sh;
			G->self = Ent (sh);
			// makevectors(sh.angles);
			bi::makevectors (E (sh)->angles);
			// if(sh.classname == "monster_army")
			if (QCPP_SEQ (E (sh)->classname, qstr::monster_army))
			{
				// sh.enemy = aimAt;
				Ent (sh).set (&qfields::enemy, Ent (aimAt));
				// EnemyFireBullets(1, normalize(aimAt.origin - sh.origin), '0 0 0');
				qc::EnemyFireBullets (1.0f, qbi::normalize (E (aimAt)->origin - E (sh)->origin), glm::vec3 (0.0f, 0.0f, 0.0f));
				// sh.enemy = was2;
				Ent (sh).set (&qfields::enemy, Ent (was2));
				// else
				// vector lorg2 = sh.origin + v_forward * 30 + v_right * 8.5 + '0 0 16';
			}
			else
			{
				v0 = E (sh)->origin + (G->v_forward * 30.0f);
				lorg2 = (v0 + (G->v_right * 8.5f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
				// LaunchLaser(lorg2, aimAt.origin - lorg2);
				qc::LaunchLaser (game::self (), lorg2, E (aimAt)->origin - lorg2);
				// self = was2;
			}
			G->self = Ent (was2);
		}
		// if(xMode == 27)
		if (xMode == 27.0f)
		{
			// entity was = self;
			// self = sh;
			const SelfScope selfScope {Ent (sh)};
			// if(sh.classname == "monster_army") { army_fire(); }
			if (QCPP_SEQ (E (sh)->classname, qstr::monster_army))
			{
				qc::army_fire ();
				// else
				// makevectors(sh.angles); // (its laser as enforcer_fire launches it, past its aim cone's wait)
			}
			else
			{
				bi::makevectors (E (sh)->angles);
				// vector lorg = sh.origin + v_forward * 30 + v_right * 8.5 + '0 0 16';
				v0 = E (sh)->origin + (G->v_forward * 30.0f);
				lorg = (v0 + (G->v_right * 8.5f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
				// LaunchLaser(lorg, VR_AI_Origin(sh.enemy) - sh.origin);
				QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), E (sh)->enemy));
				qc::LaunchLaser (game::self (), lorg, QV (OFS_RETURN) - E (sh)->origin);
				// self = was;
			}
		}
		// return;
		return;
	}
	// if(xMode >= 6 && xMode <= 8)
	t4 = xMode <= 8.0f;
	if ((xMode >= 6.0f) && t4)
	{
		// entity m = VR_Decap_TestTarget(TRUE);
		m = qc::VR_Decap_TestTarget (game::self (), G->TRUE_).ofs ();
		// if(xMode == 7)
		if (xMode == 7.0f)
		{
			// m = world;
			m = G->world.ofs ();
			// float nearest = 999999;
			nearest = 999999.0f;
			// for(entity down = nextent(world); down; down = nextent(down))
			down = bi::nextent (G->world).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!down)
					break;
				// float distance = vlen(down.origin - self.origin);
				distance = qbi::vlen (E (down)->origin - E (G->self)->origin);
				// if(down.vr_knockdown == 1 && down.health > 0 && distance < nearest)
				t0 = E (down)->vr_knockdown == 1.0f && E (down)->health > 0.0f;
				t4 = distance < nearest;
				if (t0 && t4)
				{
					// m = down;
					m = down;
					// nearest = distance;
					nearest = distance;
				}
				// }
				down = bi::nextent (Ent (down)).ofs ();
			}
		}
		// if(xMode == 7 && m != world)
		if ((xMode == 7.0f) && (m != G->world.ofs ()))
		{
			// setorigin(m, self.origin);
			bi::setorigin (Ent (m), E (G->self)->origin);
			// m.velocity = '0 0 0';
			Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// m.vr_kd_until = time + 60;
			Ent (m).set (&qfields::vr_kd_until, G->time + 60.0f);
		}
		// if(xMode == 8 && m != world)
		if ((xMode == 8.0f) && (m != G->world.ofs ()))
		{
			// m.health = 1;
			Ent (m).set (&qfields::health, 1.0f);
			// VR_Test_Fire(1, (m.absmin + m.absmax) * 0.5);
			qc::VR_Test_Fire (1.0f, (E (m)->absmin + E (m)->absmax) * 0.5f);
		}
		// for(entity body = nextent(world); body; body = nextent(body))
		body = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!body)
				break;
			// if((body.flags & FL_MONSTER) && !body.vr_gib)
			t0 = (float)((int)E (body)->flags & (int)G->FL_MONSTER_);
			t4 = t0 != 0.0f;
			if (QI (t4))
			{
				t4 = !E (body)->vr_gib;
			}
			if (t0 && t4)
			{
				// float level = VR_Liquid_Level(body);
				level = qc::VR_Liquid_Level (Ent (body));
				// body.classname, body.health, isragdoll(body), body.vr_headless, body.vr_knockdown,
				bi::isragdoll (Ent (body));
				// level, vr_liquid_type));
				bi::dprint (bi::sprintf (qstr::bodycheck_s_health_g_ragdoll_g,
				                         E (body)->classname.bits (),
				                         E (body)->health,
				                         F (OFS_RETURN),
				                         E (body)->vr_headless,
				                         E (body)->vr_knockdown,
				                         level,
				                         G->vr_liquid_type));
				// dprint(sprintf("breathcheck: %s breath=%g at=%v\n", body.classname, body.vr_liquid_air - time, body.origin));
				bi::dprint (bi::sprintf (qstr::breathcheck_s_breath_g_at_v,
				                         E (body)->classname.bits (),
				                         E (body)->vr_liquid_air - G->time,
				                         E (body)->origin));
			}
			// }
			body = bi::nextent (Ent (body)).ofs ();
		}
		// return;
		return;
	}
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 999999;
	bestDist = 999999.0f;
	// entity x = nextent(world);
	x = bi::nextent (G->world).ofs ();
	// while(x)
	for (;;)
	{
		frame.loop ();
		if (!x)
			break;
		// if((x.flags & FL_MONSTER) && x.health > 0)
		t0 = (float)((int)E (x)->flags & (int)G->FL_MONSTER_);
		t4 = t0 != 0.0f;
		if (QI (t4))
		{
			t4 = E (x)->health > 0.0f;
		}
		if (t0 && t4)
		{
			// float d = vlen(x.origin - self.origin);
			d = qbi::vlen (E (x)->origin - E (G->self)->origin);
			// if(xMode == 5)
			if (xMode == 5.0f)
			{
				// x.vr_knockdown, x.health, isragdoll(x), x.origin));
				bi::isragdoll (Ent (x));
				bi::dprint (bi::sprintf (qstr::knockdown_s_state_g_health_g,
				                         E (x)->classname.bits (),
				                         E (x)->vr_knockdown,
				                         E (x)->health,
				                         F (OFS_RETURN),
				                         E (x)->origin));
				// else if(xMode == 1)
			}
			else if (xMode == 1.0f)
			{
				// if(x.vr_knockdown == 1 && !VR_TestSkips(x))
				t0 = E (x)->vr_knockdown == 1.0f;
				if (QI (t0))
				{
					t4 = !qc::VR_TestSkips (Ent (x));
				}
				if (t0 && t4)
				{
					// x.vr_kd_until = time;
					Ent (x).set (&qfields::vr_kd_until, G->time);
				}
				// else if(d < bestDist && !VR_TestSkips(x) &&
			}
			else
			{
				t0 = d < bestDist;
				if (QI (t0))
				{
					t4 = !qc::VR_TestSkips (Ent (x));
				}
				t0 = t0 && t4;
				if (QI (t0))
				{
					// ((xMode == 0 || (xMode >= 21 && xMode <= 24)) ? (!x.vr_knockdown && x.vr_kd_chance_h) :
					t4 = xMode == 0.0f;
					if (!QI (t4))
					{
						t5 = (xMode >= 21.0f) && (xMode <= 24.0f);
					}
					if (t4 || t5)
					{
						t5 = E (x)->vr_kd_chance_h;
						ternary = QI ((!E (x)->vr_knockdown) && t5);
						// x.vr_knockdown == 1))
					}
					else
					{
						ternary = QI (E (x)->vr_knockdown == 1.0f);
					}
				}
				if (t0 && QF (ternary))
				{
					// best = x;
					best = x;
					// bestDist = d;
					bestDist = d;
				}
				// x = nextent(x);
			}
		}
		x = bi::nextent (Ent (x)).ofs ();
	}
	// }
	// if(xMode == 1 || xMode == 5)
	if ((xMode == 1.0f) || (xMode == 5.0f))
	{
		// return;
		return;
	}
	// if(xMode == 10)
	if (xMode == 10.0f)
	{
		// entity near = world;
		near_ = G->world.ofs ();
		// float nearest = 999999;
		nearest_77529 = 999999.0f;
		// for(entity y = nextent(world); y; y = nextent(y))
		y = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!y)
				break;
			// if((y.flags & FL_MONSTER) && y.health > 0 && !VR_TestSkips(y) && vlen(y.origin - self.origin) < nearest)
			t0 = (float)((int)E (y)->flags & (int)G->FL_MONSTER_);
			t4 = t0 != 0.0f;
			if (QI (t4))
			{
				t4 = E (y)->health > 0.0f;
			}
			t0 = t0 && t4;
			if (QI (t0))
			{
				t4 = !qc::VR_TestSkips (Ent (y));
			}
			t0 = t0 && t4;
			if (QI (t0))
			{
				t4 = qbi::vlen (E (y)->origin - E (G->self)->origin) < nearest_77529;
			}
			if (t0 && t4)
			{
				// near = y;
				near_ = y;
				// nearest = vlen(y.origin - self.origin);
				nearest_77529 = qbi::vlen (E (y)->origin - E (G->self)->origin);
			}
			// }
			y = bi::nextent (Ent (y)).ofs ();
		}
		// if(near == world)
		if (near_ == G->world.ofs ())
		{
			// dprint("whynot: no living monster\n");
			bi::dprint (qstr::whynot_no_living_monster_nl);
			// return;
			return;
		}
		// VR_Knockdown_WhyNot(near);
		qc::VR_Knockdown_WhyNot (game::self (), Ent (near_));
		// return;
		return;
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("knockdown test: no monster\n");
		bi::dprint (qstr::knockdown_test_no_monster_nl);
		// return;
		return;
	}
	// if(xMode == 21 || xMode == 22)
	if ((xMode == 21.0f) || (xMode == 22.0f))
	{
		// vector away = best.origin - self.origin;
		away = E (best)->origin - E (G->self)->origin;
		// away_z = 0;
		away.z = 0.0f;
		// vr_bash_exhaust_dmg = 0;
		G->vr_bash_exhaust_dmg = 0.0f;
		// vr_bash_exhaust_push = 0;
		G->vr_bash_exhaust_push = 0.0f;
		// float two = xMode == 22;
		two = xMode == 22.0f;
		// if(best.enemy != self)
		if (E (best)->enemy != G->self)
		{
			// best.enemy = self;
			Ent (best).set (&qfields::enemy, G->self);
		}
		// vr_test_shove_run = max(0, cvar_hget(cvarh_vr_test_shove_run));
		G->vr_test_shove_run = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_test_shove_run));
		// dprint(sprintf("knockdown test: %s shove of %s%s\n", two ? "two-handed" : "one-handed", best.classname,
		if (two != 0.0f)
		{
			ternary_77535 = qstr::two_handed.id ();
		}
		else
		{
			ternary_77535 = qstr::one_handed.id ();
			// vr_test_shove_run > 0 ? sprintf(", running at %g u/s", vr_test_shove_run) : ""));
		}
		if (G->vr_test_shove_run > 0.0f)
		{
			t0 = bi::sprintf (qstr::running_at_g_u_s, G->vr_test_shove_run).bits ();
			ternary_77536 = QI (t0);
		}
		else
		{
			ternary_77536 = qstr::empty.id ();
		}
		bi::dprint (
		    bi::sprintf (qstr::knockdown_test_s_shove_of_s, ternary_77535, E (best)->classname.bits (), ternary_77536));
		// VR_Bash_Hit(best, best.origin, normalize(away), QVR_HITKIND_SHOVE, two ? -1 : cVR_MainHand,
		v0 = qbi::normalize (away);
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
		F (OFS_RETURN) = qc::VR_Shove_HandsPush (two);
		qc::VR_Bash_Hit (Ent (best),
		                 E (best)->origin,
		                 v0,
		                 G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		                 ternary_77537,
		                 ternary_77538,
		                 F (OFS_RETURN));
		// vr_test_shove_run = 0;
		G->vr_test_shove_run = 0.0f;
		// return;
		return;
	}
	// if(xMode == 23 || xMode == 24)
	t4 = xMode == 24.0f;
	if ((xMode == 23.0f) || t4)
	{
		// if(xMode == 23)
		if (xMode == 23.0f)
		{
			// T_Damage(best, self, self, 30);
			qc::T_Damage (Ent (best), G->self, G->self, 30.0f);
			// else
			// vector short = best.origin - normalize(best.origin - self.origin) * 150;
		}
		else
		{
			v0 = E (best)->origin;
			v1 = qbi::normalize (E (best)->origin - E (G->self)->origin) * 150.0f;
			short_ = v0 - v1;
			// short_z = best.absmin_z + 2;
			short_.z = E (best)->absmin.z + 2.0f;
			// VR_Test_Fire(2, short);
			qc::VR_Test_Fire (2.0f, short_);
			// xMode == 23 ? "hit for 30" : "a grenade fired near it", best.vr_knockdown, isragdoll(best), best.health,
		}
		if (xMode == 23.0f)
		{
			ternary_77542 = qstr::hit_for_30.id ();
		}
		else
		{
			ternary_77542 = qstr::a_grenade_fired_near_it.id ();
		}
		bi::isragdoll (Ent (best));
		// best.solid));
		bi::dprint (bi::sprintf (qstr::knockdown_test_s_s_state_g,
		                         E (best)->classname.bits (),
		                         ternary_77542,
		                         E (best)->vr_knockdown,
		                         F (OFS_RETURN),
		                         E (best)->health,
		                         E (best)->solid));
		// return;
		return;
	}
	// if(xMode == 0)
	if (xMode == 0.0f)
	{
		// if(!(canragdoll(best)) || !VR_Knockdown_MakeRoom(best))
		if (!bi::canragdoll (Ent (best)) || !qc::VR_Knockdown_MakeRoom (Ent (best)))
		{
			// dprint(sprintf("knockdown test: %s cannot be knocked down\n", best.classname));
			bi::dprint (bi::sprintf (qstr::knockdown_test_s_cannot_be_knocked, E (best)->classname.bits ()));
			// return;
			return;
		}
		// vector dir = normalize(best.origin - self.origin);
		dir = qbi::normalize (E (best)->origin - E (G->self)->origin);
		// dir_z = 0;
		dir.z = 0.0f;
		// best.velocity = normalize(dir) * 220 + '0 0 120';
		v0 = qbi::normalize (dir) * 220.0f;
		Ent (best).set (&qfields::velocity, v0 + glm::vec3 (0.0f, 0.0f, 120.0f));
		// dprint(sprintf("knockdown test: %s down: %g\n", best.classname, VR_Knockdown_Start(best)));
		F (OFS_RETURN) = qc::VR_Knockdown_Start (Ent (best));
		bi::dprint (bi::sprintf (qstr::knockdown_test_s_down_g_nl, E (best)->classname.bits (), F (OFS_RETURN)));
		// return;
		return;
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
			ternary_77548 = E (best)->health;
		}
		else
		{
			ternary_77548 = E (best)->health + 200.0f;
		}
		ternary_77547 = ternary_77548;
	}
	dmg = ternary_77547;
	// dprint(sprintf("knockdown test: %s hit for %g\n", best.classname, dmg));
	bi::dprint (bi::sprintf (qstr::knockdown_test_s_hit_for_g, E (best)->classname.bits (), dmg));
	// T_Damage(best, self, self, dmg);
	qc::T_Damage (Ent (best), G->self, G->self, dmg);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Knockdown_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_Knockdown_Test (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
