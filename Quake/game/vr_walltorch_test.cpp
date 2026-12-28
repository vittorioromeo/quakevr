// vr_walltorch_test.cpp -- the game code of QuakeC's vr_walltorch_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_walltorch_test.h"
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
constexpr int VR_WallTorch_TestShot = 1695;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm light_torch_small_walltorch {55270}; // "light_torch_small_walltorch"
constexpr game::StrImm n1 {54936}; // "-1"
constexpr game::StrImm test_immediate_grip {55335}; // "test immediate grip"
constexpr game::StrImm vr_test_walltorch_shot {53338}; // "vr_test_walltorch_shot"
constexpr game::StrImm walltorch_grip_result_detached_g_held {55336}; // "walltorch grip result: detached=%g held=%g\n"
constexpr game::StrImm walltorch_result_kind_g_detached_g {55332}; // "walltorch result: kind %g detached=%g held=%g blood=%g mi..."
constexpr game::StrImm walltorch_test_a_blast_at_it {55338}; // "walltorch test: a blast at it\n"
constexpr game::StrImm walltorch_test_a_lightning_bolt_at {55337}; // "walltorch test: a lightning bolt at it\n"
constexpr game::StrImm walltorch_test_kind_g_at_the {55334}; // "walltorch test: kind %g at the wall torch at %v\n"
constexpr game::StrImm walltorch_test_no_loose_prop_to {55339}; // "walltorch test: no loose prop to throw\n"
constexpr game::StrImm walltorch_test_no_wall_torch_on {55333}; // "walltorch test: no wall torch on a wall within reach (%g ..."
constexpr game::StrImm walltorch_test_s_sent_at_it {55340}; // "walltorch test: %s sent at it along %v at %g m/s\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_walltorch_test.qc:6
void VR_WallTorch_TestShot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_TestShot);
	float kind, best, all, d, d_77511, speed, ternary, ternary_77520, t0, t7, t8;
	int t6 = I (80526); // (read before written on a path: the VM's slot)
	int t9 = I (80529); // (read before written on a path: the VM's slot)
	int t, e, blast, p, e_77510;
	glm::vec3 mid, to, dir, dir_77521, v0;
	// if(vr_wt_test_until && time >= vr_wt_test_until)
	if (G->vr_wt_test_until && (G->time >= G->vr_wt_test_until))
	{
		// vr_wt_test_target.wt_state != 0, vr_wt_test_target.carry_player == self,
		t0 = E (G->vr_wt_test_target)->wt_state != 0.0f;
		t6 = QI (E (G->vr_wt_test_target)->carry_player == G->self);
		// vr_blood_sent - vr_wt_test_blood, vr_wt_test_missile != world && vr_wt_test_missile.model != string_null));
		t7 = G->vr_blood_sent - G->vr_wt_test_blood;
		t8 = G->vr_wt_test_missile != G->world;
		if (QI (t8))
		{
			t9 = QI (QCPP_SNE (E (G->vr_wt_test_missile)->model, G->string_null));
		}
		bi::dprint (
		    bi::sprintf (qstr::walltorch_result_kind_g_detached_g, G->vr_wt_test_kind, t0, t6, t7, float (t8 && QF (t9))));
		// vr_wt_test_until = 0;
		G->vr_wt_test_until = 0.0f;
	}
	// float kind = cvar_hget(cvarh_vr_test_walltorch_shot);
	kind = qbi::cvar_hget (G->cvarh_vr_test_walltorch_shot);
	// if(kind < 0)
	if (kind < 0.0f)
	{
		// return;
		return;
	}
	// cvar_set("vr_test_walltorch_shot", "-1");
	bi::cvar_set (qstr::vr_test_walltorch_shot, qstr::n1);
	// if(self.health <= 0)
	if (E (G->self)->health <= 0.0f)
	{
		// return;
		return;
	}
	// entity t = world;
	t = G->world.ofs ();
	// float best = VR_WALLTORCH_TEST_REACH;
	best = qk::VR_WALLTORCH_TEST_REACH;
	// float all = 0; // (how many this map has at all: so that no wall torch within reach says the map has none)
	all = 0.0f;
	// for(entity e = nextent(world); e != world; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(e != G->world.ofs ()))
			break;
		// if(e.classname != "light_torch_small_walltorch" || e.wt_state != 0)
		t0 = QCPP_SNE (E (e)->classname, qstr::light_torch_small_walltorch);
		if (!QI (t0))
		{
			t6 = QI (E (e)->wt_state != 0.0f);
		}
		if (t0 || QF (t6))
		{
			// continue;
			// all = all + 1;
		}
		else
		{
			all = all + 1.0f;
			// float d = vlen(e.origin - self.origin);
			d = qbi::vlen (E (e)->origin - E (G->self)->origin);
			// if(d < best)
			if (d < best)
			{
				// best = d;
				best = d;
				// t = e;
				t = e;
			}
			// }
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// if(t == world)
	if (t == G->world.ofs ())
	{
		// dprint(sprintf("walltorch test: no wall torch on a wall within reach (%g in this map)\n", all));
		bi::dprint (bi::sprintf (qstr::walltorch_test_no_wall_torch_on, all));
		// return;
		return;
	}
	// vector mid = 0.5 * (t.absmin + t.absmax);
	mid = 0.5f * (E (t)->absmin + E (t)->absmax);
	// dprint(sprintf("walltorch test: kind %g at the wall torch at %v\n", kind, t.origin));
	bi::dprint (bi::sprintf (qstr::walltorch_test_kind_g_at_the, kind, E (t)->origin));
	// vr_wt_test_target = t;
	G->vr_wt_test_target = Ent (t);
	// vr_wt_test_missile = world;
	G->vr_wt_test_missile = G->world;
	// vr_wt_test_kind = kind;
	G->vr_wt_test_kind = kind;
	// vr_wt_test_blood = vr_blood_sent;
	G->vr_wt_test_blood = G->vr_blood_sent;
	// vr_wt_test_until = time + 1;
	G->vr_wt_test_until = G->time + 1.0f;
	// if(kind == 23)
	if (kind == 23.0f)
	{
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, mid, normalize(mid - self.origin));
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, mid, qbi::normalize (mid - E (G->self)->origin));
		// T_Damage(t, self, self, 20);
		qc::T_Damage (Ent (t), G->self, G->self, 20.0f);
		// VR_HitBloodSplash(t, mid, 20);
		qc::VR_HitBloodSplash (Ent (t), mid, 20.0f);
		// VR_HitBlood(t, mid, '0 0 0', 20);
		qc::VR_HitBlood (Ent (t), mid, glm::vec3 (0.0f, 0.0f, 0.0f), 20.0f);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// return;
		return;
	}
	// if(kind == 24)
	if (kind == 24.0f)
	{
		// VR_WallTorch_Grip(t, self, cVR_MainHand, "test immediate grip");
		qc::VR_WallTorch_Grip (Ent (t), G->self, qk::cVR_MainHand, qstr::test_immediate_grip);
		// dprint(sprintf("walltorch grip result: detached=%g held=%g\n", t.wt_state != 0, t.carry_player == self));
		bi::dprint (bi::sprintf (qstr::walltorch_grip_result_detached_g_held,
		                         float (E (t)->wt_state != 0.0f),
		                         float (E (t)->carry_player == G->self)));
		// return;
		return;
	}
	// if(kind >= VR_WALLTORCH_TEST_BOLT && kind != 25 && kind != 26) // (25, 26: a prop flung, below)
	t0 = (kind >= qk::VR_WALLTORCH_TEST_BOLT) && (kind != 25.0f);
	t6 = QI (kind != 26.0f);
	if (t0 && QF (t6))
	{
		// if(kind == VR_WALLTORCH_TEST_BOLT)
		if (kind == qk::VR_WALLTORCH_TEST_BOLT)
		{
			// dprint("walltorch test: a lightning bolt at it\n");
			bi::dprint (qstr::walltorch_test_a_lightning_bolt_at);
			// LightningDamage(self.origin + self.view_ofs, mid, self, cvar_hget(cvarh_vr_dmg_lightning));
			v0 = E (G->self)->origin + E (G->self)->view_ofs;
			qc::LightningDamage (v0, mid, G->self, qbi::cvar_hget (G->cvarh_vr_dmg_lightning));
			// return;
			return;
		}
		// entity blast = spawn();
		blast = bi::spawn ().ofs ();
		// setorigin(blast, t.origin);
		bi::setorigin (Ent (blast), E (t)->origin);
		// dprint("walltorch test: a blast at it\n");
		bi::dprint (qstr::walltorch_test_a_blast_at_it);
		// T_RadiusDamage(blast, self, VR_WALLTORCH_TEST_BLAST_RADIUS, world);
		qc::T_RadiusDamage (Ent (blast), G->self, qk::VR_WALLTORCH_TEST_BLAST_RADIUS, G->world);
		// remove(blast);
		bi::remove (Ent (blast));
		// return;
		return;
	}
	// if(kind >= VR_WALLTORCH_TEST_THROW)
	if (kind >= qk::VR_WALLTORCH_TEST_THROW)
	{
		// entity p = world;
		p = G->world.ofs ();
		// best = VR_WALLTORCH_TEST_PROPS;
		best = qk::VR_WALLTORCH_TEST_PROPS;
		// for(entity e = nextent(world); e != world; e = nextent(e))
		e_77510 = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!(e_77510 != G->world.ofs ()))
				break;
			// if(!e.vr_rigid || e.carry_player != world || e == t ||
			t0 = !E (e_77510)->vr_rigid;
			if (!QI (t0))
			{
				t6 = QI (E (e_77510)->carry_player != G->world);
			}
			t0 = t0 || QF (t6);
			t6 = QI (e_77510 == t);
			t0 = t0 || QF (t6);
			if (!QI (t0))
			{
				// !(e.touch == forcegrabbable_touch || e.vr_impact))
				t6 = QI (!((E (e_77510)->touch == G->forcegrabbable_touch) || E (e_77510)->vr_impact.bits ()));
			}
			if (t0 || QF (t6))
			{
				// continue;
				// float d = vlen(e.origin - self.origin);
			}
			else
			{
				d_77511 = qbi::vlen (E (e_77510)->origin - E (G->self)->origin);
				// if(d < best)
				if (d_77511 < best)
				{
					// best = d;
					best = d_77511;
					// p = e;
					p = e_77510;
				}
				// }
			}
			e_77510 = bi::nextent (Ent (e_77510)).ofs ();
		}
		// if(p == world)
		if (p == G->world.ofs ())
		{
			// dprint("walltorch test: no loose prop to throw\n");
			bi::dprint (qstr::walltorch_test_no_loose_prop_to);
			// return;
			return;
		}
		// vector to = normalize(mid - (self.origin + self.view_ofs)); // (the line from your eyes to it)
		to = qbi::normalize (mid - (E (G->self)->origin + E (G->self)->view_ofs));
		// dir_x = -to_y;
		dir.x = 0.0f - to.y;
		// dir_y = to_x;
		dir.y = to.x;
		// dir_z = 0;
		dir.z = 0.0f;
		// float speed = cvar_hget(cvarh_vr_test_fling_speed) * VRMetersToUnits() * (kind == 26 ? 0.2 : 1);
		t0 = qbi::cvar_hget (G->cvarh_vr_test_fling_speed);
		t0 = t0 * qc::VRMetersToUnits ();
		if (kind == 26.0f)
		{
			ternary = 0.200000003f;
		}
		else
		{
			ternary = 1.0f;
		}
		speed = t0 * ternary;
		// p.owner = world;
		Ent (p).set (&qfields::owner, G->world);
		// p.carry_player = world;
		Ent (p).set (&qfields::carry_player, G->world);
		// p.carry_letgo = world;
		Ent (p).set (&qfields::carry_letgo, G->world);
		// p.throwhit = (kind == 25 || kind == 26) ? QVR_THROWHIT_HIT : QVR_THROWHIT_NEVER_HIT; // (20: a throw, not a prop resting where it fell)
		if ((kind == 25.0f) || (kind == 26.0f))
		{
			ternary_77520 = qk::QVR_THROWHIT_HIT;
		}
		else
		{
			ternary_77520 = qk::QVR_THROWHIT_NEVER_HIT;
		}
		Ent (p).set (&qfields::throwhit, ternary_77520);
		// p.vr_fling_hit = 0;
		Ent (p).set (&qfields::vr_fling_hit, 0.0f);
		// p.fg_state = 0;
		Ent (p).set (&qfields::fg_state, 0.0f);
		// p.flags = p.flags - (p.flags & FL_ONGROUND);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_ONGROUND);
		Ent (p).set (&qfields::flags, t0);
		// setorigin(p, mid - dir * (0.5 * max(t.size_x, t.size_y) + 40) - 0.5 * (p.mins + p.maxs));
		t0 = 0.5f * qbi::max_ (E (t)->size.x, E (t)->size.y);
		bi::setorigin (Ent (p), (mid - (dir * (t0 + 40.0f))) - (0.5f * (E (p)->mins + E (p)->maxs)));
		// p.velocity = dir * speed;
		Ent (p).set (&qfields::velocity, dir * speed);
		// cvar_hget(cvarh_vr_test_fling_speed)));
		bi::dprint (bi::sprintf (qstr::walltorch_test_s_sent_at_it,
		                         E (p)->classname.bits (),
		                         dir,
		                         qbi::cvar_hget (G->cvarh_vr_test_fling_speed)));
		// return;
		return;
	}
	// vr_wt_test_missile = VR_Test_Fire(kind, mid);
	G->vr_wt_test_missile = qc::VR_Test_Fire (kind, mid);
	// if(kind == 2 && vr_wt_test_missile != world)
	if ((kind == 2.0f) && (G->vr_wt_test_missile != G->world))
	{
		// vector dir = normalize(mid - (self.origin + self.view_ofs));
		dir_77521 = qbi::normalize (mid - (E (G->self)->origin + E (G->self)->view_ofs));
		// setorigin(vr_wt_test_missile, mid - dir * 40);
		bi::setorigin (G->vr_wt_test_missile, mid - (dir_77521 * 40.0f));
		// vr_wt_test_missile.velocity = dir * 800;
		G->vr_wt_test_missile.set (&qfields::velocity, dir_77521 * 800.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_WallTorch_TestShot ()
{
	float* const qg = qcvm->globals;
	qc::VR_WallTorch_TestShot ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
