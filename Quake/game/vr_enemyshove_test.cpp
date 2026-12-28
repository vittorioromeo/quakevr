// vr_enemyshove_test.cpp -- the game code of QuakeC's vr_enemyshove_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_melee.h"
#include "decls/weapons.h"
#include "gview/vr_enemyshove_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"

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
constexpr int VR_Climb_TestBlastGo = 2039;
constexpr int VR_Climb_TestBlast = 2040;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm climb_test_a_blast_at_your {55934}; // "climb test: a blast at your feet in 3 s\n"
constexpr game::StrImm climb_test_a_blast_of_60 {55932}; // "climb test: a blast of 60 at %v, the player at %v\n"
constexpr game::StrImm enemy_shove_no_monster_within_200 {55930}; // "enemy shove: no monster within 200 units to shove\n"
constexpr game::StrImm enemy_shove_test_shoving_s_0f {55931}; // "enemy shove: test: shoving %s %.0f units away (frame %g)\n"
constexpr game::StrImm vr_testblast {55933}; // "vr_testblast"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_enemyshove_test.qc:8
void VR_EnemyShove_TestShoveNearest ()
{
	QCPP_ENTERF (2038);
	float bestDist, t0, t2;
	int best, e;
	glm::vec3 dir;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 200;
	bestDist = 200.0f;
	// entity e = findradius(self.origin, 200);
	RadiusList inRange (E (G->self)->origin, 200.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		QCPP_LOOP ();
		if (!e)
			break;
		// if((e.flags & FL_MONSTER) && e.health > 0 && vlen(e.origin - self.origin) < bestDist)
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		t2 = t0 != 0.0f;
		if (QI (t2))
		{
			t2 = E (e)->health > 0.0f;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist;
		}
		if (t0 && t2)
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - self.origin);
			bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		// e = e.chain;
		e = inRange.next ();
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("enemy shove: no monster within 200 units to shove\n");
		bi::dprint (qstr::enemy_shove_no_monster_within_200);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// vector dir = best.origin - self.origin;
	dir = E (best)->origin - E (G->self)->origin;
	// dir_z = 0;
	dir.z = 0.0f;
	// vr_bash_exhaust_dmg = 0;
	G->vr_bash_exhaust_dmg = 0.0f;
	// vr_bash_exhaust_push = 0;
	G->vr_bash_exhaust_push = 0.0f;
	// dprint(sprintf("enemy shove: test: shoving %s %.0f units away (frame %g)\n", best.classname, bestDist, best.frame));
	bi::dprint (bi::sprintf (qstr::enemy_shove_test_shoving_s_0f, E (best)->classname.bits (), bestDist, E (best)->frame));
	// VR_Bash_Hit(best, best.origin, normalize(dir), QVR_HITKIND_SHOVE, -1, 1, 1);
	qc::VR_Bash_Hit (Ent (best), E (best)->origin, qbi::normalize (dir), qk::QVR_HITKIND_SHOVE, -1.0f, 1.0f, 1.0f);
	// };
	QCPP_LEAVE ();
	return;
}

// vr_enemyshove_test.qc:38
void VR_Climb_TestBlastGo ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Climb_TestBlastGo);
	int p;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// makevectors('0 1 0' * p.v_viewangle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	// setorigin(self, p.origin + v_forward * 12 - '0 0 20');
	bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 12.0f)) - glm::vec3 (0.0f, 0.0f, 20.0f));
	// dprint(sprintf("climb test: a blast of 60 at %v, the player at %v\n", self.origin, p.origin));
	bi::dprint (bi::sprintf (qstr::climb_test_a_blast_of_60, E (G->self)->origin, E (p)->origin));
	// T_RadiusDamage(self, world, 60, world);
	qc::T_RadiusDamage (G->self, G->world, 60.0f, G->world);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion (game::self ());
	// };
}

// vr_enemyshove_test.qc:51
void VR_Climb_TestBlast (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Climb_TestBlast);
	int b;
	// entity b = spawn();
	b = bi::spawn ().ofs ();
	// b.classname = "vr_testblast";
	Ent (b).set (&qfields::classname, qstr::vr_testblast);
	// b.owner = self;
	Ent (b).set (&qfields::owner, self);
	// b.think = VR_Climb_TestBlastGo;
	Ent (b).set (&qfields::think, G->VR_Climb_TestBlastGo);
	// b.nextthink = time + 3;
	Ent (b).set (&qfields::nextthink, G->time + 3.0f);
	// dprint("climb test: a blast at your feet in 3 s\n");
	bi::dprint (qstr::climb_test_a_blast_at_your);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_EnemyShove_TestShoveNearest ()
{
	float* const qg = qcvm->globals;
	qc::VR_EnemyShove_TestShoveNearest ();
	QCPP_DONEG ();
}
void VR_Climb_TestBlastGo ()
{
	float* const qg = qcvm->globals;
	qc::VR_Climb_TestBlastGo ();
	QCPP_DONEG ();
}
void VR_Climb_TestBlast ()
{
	float* const qg = qcvm->globals;
	qc::VR_Climb_TestBlast (game::self ());
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
