// vr_knockdown_test.cpp -- the game code of QuakeC's vr_knockdown_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Knockdown_Test = 9366;
constexpr int SUB_Null = 879;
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
	float t0;
	int ternary = I (77527); // (read before written on a path: the VM's slot)
	int ternary_77536;
	if (xMode == 70.0f)
	{
		// a buzzsaw on the nearest ragdoll (its blade cuts ragdolls)
		qc::VR_Buzzsaw_Test ();
		return;
	}
	if ((xMode >= 40.0f) && (xMode < 50.0f))
	{
		// (vr_hitstagger.qc: hits that unbalance)
		qc::VR_HitStagger_Test (xMode);
		return;
	}
	float t4 = xMode < 66.0f;
	if ((xMode >= 50.0f) && t4)
	{
		// (vr_ragimpact.qc: impacts, landing crush, manhandling)
		qc::VR_RagImpact_Test (xMode);
		return;
	}
	if (xMode == 20.0f)
	{
		float removed = 0.0f;
		int next = G->world.ofs ();
		int mon = bi::nextent (G->world).ofs ();
		while (frame.turn () && mon)
		{
			next = bi::nextent (Ent (mon)).ofs ();
			if ((float)((int)E (mon)->flags & (int)qk::FL_MONSTER) != 0.0f)
			{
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
					bi::remove (E (mon)->vr_shove);
				}
				qc::VR_Knockdown_RemoveBody (Ent (mon));
				removed = removed + 1.0f;
			}
			mon = next;
		}
		bi::dprint (bi::sprintf (qstr::knockdown_test_g_monsters_removed_nl, removed));
		return;
	}
	if (xMode == 25.0f)
	{
		int hm = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		int ho = qc::VR_Carry_Held (G->self, qk::cVR_OffHand).ofs ();
		bi::isragdoll (Ent (hm));
		bi::dprint (bi::sprintf (qstr::shield_player_health_g_at_v,
		                         E (G->self)->health,
		                         E (G->self)->origin,
		                         E (hm)->classname.bits (),
		                         E (hm)->health,
		                         F (OFS_RETURN),
		                         E (hm)->vr_corpse,
		                         E (hm)->origin));
		bi::isragdoll (Ent (ho));
		bi::dprint (bi::sprintf (qstr::shield_off_s_g_ragdoll_g,
		                         E (ho)->classname.bits (),
		                         E (ho)->health,
		                         F (OFS_RETURN),
		                         E (ho)->vr_corpse,
		                         float (ho != G->world.ofs ()),
		                         E (ho)->origin));
		return;
	}
	t4 = xMode <= 28.0f;
	if ((xMode >= 26.0f) && t4)
	{
		int sh = G->world.ofs ();
		float shd = 999999.0f;
		int s = bi::nextent (G->world).ofs ();
		while (frame.turn () && s)
		{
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
				sh = s;
				shd = qbi::vlen (E (s)->origin - E (G->self)->origin);
			}
			s = bi::nextent (Ent (s)).ofs ();
		}
		if (sh == G->world.ofs ())
		{
			bi::dprint (qstr::shield_no_shooter_nl);
			return;
		}
		Ent (sh).set (&qfields::think, game::Fn (fnum::SUB_Null));
		Ent (sh).set (&qfields::nextthink, 0.0f);
		Ent (sh).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (sh).set (&qfields::enemy, G->self);
		bi::vectoyaw (E (G->self)->origin - E (sh)->origin);
		QSETF (sh, fld::angles_y, 419883, F (OFS_RETURN));
		int aimAt = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		if (!QI (bi::isragdoll (Ent (aimAt))))
		{
			aimAt = qc::VR_Carry_Held (G->self, qk::cVR_OffHand).ofs ();
		}
		t0 = xMode == 28.0f;
		if (QI (t0))
		{
			bi::isragdoll (Ent (aimAt));
		}
		if (t0 && F (OFS_RETURN))
		{
			int was2 = G->self.ofs ();
			G->self = Ent (sh);
			bi::makevectors (E (sh)->angles);
			if (QCPP_SEQ (E (sh)->classname, qstr::monster_army))
			{
				Ent (sh).set (&qfields::enemy, Ent (aimAt));
				qc::EnemyFireBullets (1.0f, qbi::normalize (E (aimAt)->origin - E (sh)->origin), glm::vec3 (0.0f, 0.0f, 0.0f));
				Ent (sh).set (&qfields::enemy, Ent (was2));
			}
			else
			{
				glm::vec3 lorg2 = ((E (sh)->origin + (G->v_forward * 30.0f)) + (G->v_right * 8.5f)) +
				                  glm::vec3 (0.0f, 0.0f, 16.0f);
				qc::LaunchLaser (game::self (), lorg2, E (aimAt)->origin - lorg2);
			}
			G->self = Ent (was2);
		}
		if (xMode == 27.0f)
		{
			const SelfScope selfScope {Ent (sh)};
			if (QCPP_SEQ (E (sh)->classname, qstr::monster_army))
			{
				qc::army_fire ();
				// (its laser as enforcer_fire launches it, past its aim cone's wait)
			}
			else
			{
				bi::makevectors (E (sh)->angles);
				glm::vec3 lorg = ((E (sh)->origin + (G->v_forward * 30.0f)) + (G->v_right * 8.5f)) +
				                 glm::vec3 (0.0f, 0.0f, 16.0f);
				QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), E (sh)->enemy));
				qc::LaunchLaser (game::self (), lorg, QV (OFS_RETURN) - E (sh)->origin);
			}
		}
		return;
	}
	if ((xMode >= 6.0f) && (xMode <= 8.0f))
	{
		int m = qc::VR_Decap_TestTarget (game::self (), 1.0f).ofs ();
		if (xMode == 7.0f)
		{
			m = G->world.ofs ();
			float nearest = 999999.0f;
			int down = bi::nextent (G->world).ofs ();
			while (frame.turn () && down)
			{
				float distance = qbi::vlen (E (down)->origin - E (G->self)->origin);
				if (E (down)->vr_knockdown == 1.0f && E (down)->health > 0.0f && (distance < nearest))
				{
					m = down;
					nearest = distance;
				}
				down = bi::nextent (Ent (down)).ofs ();
			}
		}
		if ((xMode == 7.0f) && (m != G->world.ofs ()))
		{
			bi::setorigin (Ent (m), E (G->self)->origin);
			Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			Ent (m).set (&qfields::vr_kd_until, G->time + 60.0f);
		}
		if ((xMode == 8.0f) && (m != G->world.ofs ()))
		{
			Ent (m).set (&qfields::health, 1.0f);
			qc::VR_Test_Fire (1.0f, (E (m)->absmin + E (m)->absmax) * 0.5f);
		}
		int body = bi::nextent (G->world).ofs ();
		while (frame.turn () && body)
		{
			if ((float)((int)E (body)->flags & (int)qk::FL_MONSTER) && !E (body)->vr_gib)
			{
				float level = qc::VR_Liquid_Level (Ent (body));
				bi::isragdoll (Ent (body));
				bi::dprint (bi::sprintf (qstr::bodycheck_s_health_g_ragdoll_g,
				                         E (body)->classname.bits (),
				                         E (body)->health,
				                         F (OFS_RETURN),
				                         E (body)->vr_headless,
				                         E (body)->vr_knockdown,
				                         level,
				                         G->vr_liquid_type));
				bi::dprint (bi::sprintf (qstr::breathcheck_s_breath_g_at_v,
				                         E (body)->classname.bits (),
				                         E (body)->vr_liquid_air - G->time,
				                         E (body)->origin));
			}
			body = bi::nextent (Ent (body)).ofs ();
		}
		return;
	}
	int best = G->world.ofs ();
	float bestDist = 999999.0f;
	int x = bi::nextent (G->world).ofs ();
	while (frame.turn () && x)
	{
		if ((float)((int)E (x)->flags & (int)qk::FL_MONSTER) && (E (x)->health > 0.0f))
		{
			float d = qbi::vlen (E (x)->origin - E (G->self)->origin);
			if (xMode == 5.0f)
			{
				bi::isragdoll (Ent (x));
				bi::dprint (bi::sprintf (qstr::knockdown_s_state_g_health_g,
				                         E (x)->classname.bits (),
				                         E (x)->vr_knockdown,
				                         E (x)->health,
				                         F (OFS_RETURN),
				                         E (x)->origin));
			}
			else if (xMode == 1.0f)
			{
				if ((E (x)->vr_knockdown == 1.0f) && !qc::VR_TestSkips (Ent (x)))
				{
					Ent (x).set (&qfields::vr_kd_until, G->time);
				}
			}
			else
			{
				t0 = (d < bestDist) && !qc::VR_TestSkips (Ent (x));
				if (QI (t0))
				{
					t4 = xMode == 0.0f;
					if (!QI (t4))
					{
						t5 = (xMode >= 21.0f) && (xMode <= 24.0f);
					}
					if (t4 || t5)
					{
						t5 = E (x)->vr_kd_chance_h;
						ternary = QI ((!E (x)->vr_knockdown) && t5);
					}
					else
					{
						ternary = QI (E (x)->vr_knockdown == 1.0f);
					}
				}
				if (t0 && QF (ternary))
				{
					best = x;
					bestDist = d;
				}
			}
		}
		x = bi::nextent (Ent (x)).ofs ();
	}
	if ((xMode == 1.0f) || (xMode == 5.0f))
	{
		return;
	}
	if (xMode == 10.0f)
	{
		int near_ = G->world.ofs ();
		float nearest_77529 = 999999.0f;
		int y = bi::nextent (G->world).ofs ();
		while (frame.turn () && y)
		{
			t0 = (float)((int)E (y)->flags & (int)qk::FL_MONSTER);
			t4 = (t0 != 0.0f) && (E (y)->health > 0.0f);
			if (t0 && t4 && !qc::VR_TestSkips (Ent (y)) && (qbi::vlen (E (y)->origin - E (G->self)->origin) < nearest_77529))
			{
				near_ = y;
				nearest_77529 = qbi::vlen (E (y)->origin - E (G->self)->origin);
			}
			y = bi::nextent (Ent (y)).ofs ();
		}
		if (near_ == G->world.ofs ())
		{
			bi::dprint (qstr::whynot_no_living_monster_nl);
			return;
		}
		qc::VR_Knockdown_WhyNot (game::self (), Ent (near_));
		return;
	}
	if (best == G->world.ofs ())
	{
		bi::dprint (qstr::knockdown_test_no_monster_nl);
		return;
	}
	if ((xMode == 21.0f) || (xMode == 22.0f))
	{
		glm::vec3 away = E (best)->origin - E (G->self)->origin;
		away.z = 0.0f;
		G->vr_bash_exhaust_dmg = 0.0f;
		G->vr_bash_exhaust_push = 0.0f;
		float two = xMode == 22.0f;
		if (E (best)->enemy != G->self)
		{
			Ent (best).set (&qfields::enemy, G->self);
		}
		G->vr_test_shove_run = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_test_shove_run));
		int ternary_77535 = two != 0.0f ? qstr::two_handed.id () : qstr::one_handed.id ();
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
		glm::vec3 v0 = qbi::normalize (away);
		float ternary_77537 = two != 0.0f ? -1.0f : qk::cVR_MainHand;
		float ternary_77538 = two != 0.0f ? 1.0f : qk::VR_BASH_ONE_DAMAGE;
		float t90 = qc::VR_Shove_HandsPush (two);
		qc::VR_Bash_Hit (Ent (best), E (best)->origin, v0, 4.0f, ternary_77537, ternary_77538, t90);
		G->vr_test_shove_run = 0.0f;
		return;
	}
	if ((xMode == 23.0f) || (xMode == 24.0f))
	{
		if (xMode == 23.0f)
		{
			qc::T_Damage (Ent (best), G->self, G->self, 30.0f);
		}
		else
		{
			glm::vec3 short_ = E (best)->origin - (qbi::normalize (E (best)->origin - E (G->self)->origin) * 150.0f);
			short_.z = E (best)->absmin.z + 2.0f;
			qc::VR_Test_Fire (2.0f, short_);
		}
		int ternary_77542 = xMode == 23.0f ? qstr::hit_for_30.id () : qstr::a_grenade_fired_near_it.id ();
		bi::isragdoll (Ent (best));
		bi::dprint (bi::sprintf (qstr::knockdown_test_s_s_state_g,
		                         E (best)->classname.bits (),
		                         ternary_77542,
		                         E (best)->vr_knockdown,
		                         F (OFS_RETURN),
		                         E (best)->health,
		                         E (best)->solid));
		return;
	}
	if (xMode == 0.0f)
	{
		if (!bi::canragdoll (Ent (best)) || !qc::VR_Knockdown_MakeRoom (Ent (best)))
		{
			bi::dprint (bi::sprintf (qstr::knockdown_test_s_cannot_be_knocked, E (best)->classname.bits ()));
			return;
		}
		glm::vec3 dir = qbi::normalize (E (best)->origin - E (G->self)->origin);
		dir.z = 0.0f;
		Ent (best).set (&qfields::velocity, (qbi::normalize (dir) * 220.0f) + glm::vec3 (0.0f, 0.0f, 120.0f));
		float t91 = qc::VR_Knockdown_Start (Ent (best));
		bi::dprint (bi::sprintf (qstr::knockdown_test_s_down_g_nl, E (best)->classname.bits (), t91));
		return;
	}
	float dmg = xMode == 2.0f ? 5.0f : (xMode == 3.0f ? E (best)->health : E (best)->health + 200.0f);
	bi::dprint (bi::sprintf (qstr::knockdown_test_s_hit_for_g, E (best)->classname.bits (), dmg));
	qc::T_Damage (Ent (best), G->self, G->self, dmg);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
