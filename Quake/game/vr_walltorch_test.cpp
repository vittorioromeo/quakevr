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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_WallTorch_TestShot = 1695;
constexpr int forcegrabbable_touch = 3016;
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
	float t0;
	int t6 = I (80526); // (read before written on a path: the VM's slot)
	int t9;
	glm::vec3 dir;
	if (G->vr_wt_test_until && (G->time >= G->vr_wt_test_until))
	{
		t0 = E (G->vr_wt_test_target)->wt_state != 0.0f;
		t6 = QI (E (G->vr_wt_test_target)->carry_player == G->self);
		float t7 = G->vr_blood_sent - G->vr_wt_test_blood;
		float t8 = G->vr_wt_test_missile != G->world;
		if (QI (t8))
		{
			t9 = QI (QCPP_SNE (E (G->vr_wt_test_missile)->model, G->string_null));
		}
		bi::dprint (
		    bi::sprintf (qstr::walltorch_result_kind_g_detached_g, G->vr_wt_test_kind, t0, t6, t7, float (t8 && QF (t9))));
		G->vr_wt_test_until = 0.0f;
	}
	float kind = qbi::cvar_hget (G->cvarh_vr_test_walltorch_shot);
	if (kind < 0.0f)
	{
		return;
	}
	bi::cvar_set (qstr::vr_test_walltorch_shot, qstr::n1);
	if (E (G->self)->health <= 0.0f)
	{
		return;
	}
	int t = G->world.ofs ();
	float best = qk::VR_WALLTORCH_TEST_REACH;
	// (how many this map has at all: so that no wall torch within reach says the map has none)
	float all = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && (e != G->world.ofs ()))
	{
		t0 = QCPP_SNE (E (e)->classname, qstr::light_torch_small_walltorch);
		if (!QI (t0))
		{
			t6 = QI (E (e)->wt_state != 0.0f);
		}
		if (t0 || QF (t6))
		{
		}
		else
		{
			all = all + 1.0f;
			float d = qbi::vlen (E (e)->origin - E (G->self)->origin);
			if (d < best)
			{
				best = d;
				t = e;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (t == G->world.ofs ())
	{
		bi::dprint (bi::sprintf (qstr::walltorch_test_no_wall_torch_on, all));
		return;
	}
	glm::vec3 mid = 0.5f * (E (t)->absmin + E (t)->absmax);
	bi::dprint (bi::sprintf (qstr::walltorch_test_kind_g_at_the, kind, E (t)->origin));
	G->vr_wt_test_target = Ent (t);
	G->vr_wt_test_missile = G->world;
	G->vr_wt_test_kind = kind;
	G->vr_wt_test_blood = G->vr_blood_sent;
	G->vr_wt_test_until = G->time + 1.0f;
	if (kind == 23.0f)
	{
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, mid, qbi::normalize (mid - E (G->self)->origin));
		qc::T_Damage (Ent (t), G->self, G->self, 20.0f);
		qc::VR_HitBloodSplash (Ent (t), mid, 20.0f);
		qc::VR_HitBlood (Ent (t), mid, glm::vec3 (0.0f, 0.0f, 0.0f), 20.0f);
		qc::VR_Hit_End ();
		return;
	}
	if (kind == 24.0f)
	{
		qc::VR_WallTorch_Grip (Ent (t), G->self, qk::cVR_MainHand, qstr::test_immediate_grip);
		bi::dprint (bi::sprintf (qstr::walltorch_grip_result_detached_g_held,
		                         float (E (t)->wt_state != 0.0f),
		                         float (E (t)->carry_player == G->self)));
		return;
	}
	// (25, 26: a prop flung, below)
	if ((kind >= qk::VR_WALLTORCH_TEST_BOLT) && (kind != 25.0f) && (kind != 26.0f))
	{
		if (kind == qk::VR_WALLTORCH_TEST_BOLT)
		{
			bi::dprint (qstr::walltorch_test_a_lightning_bolt_at);
			qc::LightningDamage (E (G->self)->origin + E (G->self)->view_ofs,
			                     mid,
			                     G->self,
			                     qbi::cvar_hget (G->cvarh_vr_dmg_lightning));
			return;
		}
		int blast = bi::spawn ().ofs ();
		bi::setorigin (Ent (blast), E (t)->origin);
		bi::dprint (qstr::walltorch_test_a_blast_at_it);
		qc::T_RadiusDamage (Ent (blast), G->self, qk::VR_WALLTORCH_TEST_BLAST_RADIUS, G->world);
		bi::remove (Ent (blast));
		return;
	}
	if (kind >= qk::VR_WALLTORCH_TEST_THROW)
	{
		int p = G->world.ofs ();
		best = qk::VR_WALLTORCH_TEST_PROPS;
		int e_77510 = bi::nextent (G->world).ofs ();
		while (frame.turn () && (e_77510 != G->world.ofs ()))
		{
			if (!E (e_77510)->vr_rigid || (E (e_77510)->carry_player != G->world) || (e_77510 == t) ||
			    !((E (e_77510)->touch == game::Fn (fnum::forcegrabbable_touch)) || E (e_77510)->vr_impact.bits ()))
			{
			}
			else
			{
				float d_77511 = qbi::vlen (E (e_77510)->origin - E (G->self)->origin);
				if (d_77511 < best)
				{
					best = d_77511;
					p = e_77510;
				}
			}
			e_77510 = bi::nextent (Ent (e_77510)).ofs ();
		}
		if (p == G->world.ofs ())
		{
			bi::dprint (qstr::walltorch_test_no_loose_prop_to);
			return;
		}
		// (the line from your eyes to it)
		glm::vec3 to = qbi::normalize (mid - (E (G->self)->origin + E (G->self)->view_ofs));
		dir.x = 0.0f - to.y;
		dir.y = to.x;
		dir.z = 0.0f;
		t0 = qbi::cvar_hget (G->cvarh_vr_test_fling_speed);
		t0 = t0 * qc::VRMetersToUnits ();
		float speed = t0 * (kind == 26.0f ? 0.200000003f : 1.0f);
		Ent (p).set (&qfields::owner, G->world);
		Ent (p).set (&qfields::carry_player, G->world);
		Ent (p).set (&qfields::carry_letgo, G->world);
		// (20: a throw, not a prop resting where it fell)
		Ent (p).set (&qfields::throwhit,
		             (kind == 25.0f) || (kind == 26.0f) ? qk::QVR_THROWHIT_HIT : qk::QVR_THROWHIT_NEVER_HIT);
		Ent (p).set (&qfields::vr_fling_hit, 0.0f);
		Ent (p).set (&qfields::fg_state, 0.0f);
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_ONGROUND));
		bi::setorigin (Ent (p),
		               (mid - (dir * ((0.5f * qbi::max_ (E (t)->size.x, E (t)->size.y)) + 40.0f))) -
		                   (0.5f * (E (p)->mins + E (p)->maxs)));
		Ent (p).set (&qfields::velocity, dir * speed);
		bi::dprint (bi::sprintf (qstr::walltorch_test_s_sent_at_it,
		                         E (p)->classname.bits (),
		                         dir,
		                         qbi::cvar_hget (G->cvarh_vr_test_fling_speed)));
		return;
	}
	G->vr_wt_test_missile = qc::VR_Test_Fire (kind, mid);
	if ((kind == 2.0f) && (G->vr_wt_test_missile != G->world))
	{
		glm::vec3 dir_77521 = qbi::normalize (mid - (E (G->self)->origin + E (G->self)->view_ofs));
		bi::setorigin (G->vr_wt_test_missile, mid - (dir_77521 * 40.0f));
		G->vr_wt_test_missile.set (&qfields::velocity, dir_77521 * 800.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
