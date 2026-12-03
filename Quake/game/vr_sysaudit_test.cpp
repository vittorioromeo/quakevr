// vr_sysaudit_test.cpp -- vr_systems_test 52: the systems audit's fixes (ROUND26.md, "sysaudit") that game code alone can
// check, synchronous (one server frame), its entities removed after. Any map, any open floor.
//   blast   one explosion (T_RadiusDamage) by the player with two trigger_explosion targets in it: both are hurt (the
//           global IsExplosionDamage was cleared by the first victim, so a trigger_explosion after it took nothing),
//           and the flag is down once the blast is over (it stayed up when a victim went past T_DamageDeal: AD's, and
//           the next bullet counted as a blast)
//   impactsound (sysaudit2) two things hit in one frame each make their impact sound; one hit again that frame not
//   statue  (sysaudit2) a Rogue stone knight is stone and bleeds for no hit (one rule: VR_Hit_Statue); a knight armour
// Written on game_ent.h. A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_sysaudit_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#ifdef QVR_TESTS

namespace
{
using game::Ent;
using game::Str;

constexpr float targetHealth = 1000.0f; // (not killed: the blast's damage read off its health)
constexpr float blastDamage = 60.0f; // (findradius: 100 units; the targets 16 units off its middle)
constexpr float damageYes = 1.0f; // DAMAGE_YES
constexpr float solidBbox = 2.0f; // SOLID_BBOX

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}
namespace bi = game::bi;

// A shootable box at `at` named trigger_explosion (T_DamageDeal hurts one only while IsExplosionDamage is up).
Ent blastTarget (const glm::vec3& at)
{
	const Ent t = bi::spawn ();
	t.set (&qfields::classname, Str::engine ("trigger_explosion"));
	t.set (&qfields::solid, solidBbox);
	t.set (&qfields::takedamage, damageYes);
	t.set (&qfields::health, targetHealth);
	bi::setsize (t, glm::vec3 (-8.0f), glm::vec3 (8.0f));
	bi::setorigin (t, at);
	return t;
}
} // namespace

namespace qc
{
void VR_SysAuditTest_Start ()
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const Ent self0 = game::self (), other0 = game::other ();
	qc::VR_Test_BeginFlags (Str::engine ("sysaudit_test"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	const Ent p = qc::VR_Player ();
	if (!p)
	{
		check (false, "a player in the game");
		qc::VR_Test_Verdict ();
		return;
	}

	// blast: the inflictor at his chest, the targets either side of it (the player in it too: god in the script)
	const glm::vec3 mid = p->origin + glm::vec3 (0.0f, 0.0f, 8.0f);
	const Ent bomb = bi::spawn ();
	bi::setorigin (bomb, mid);
	const Ent a = blastTarget (mid + glm::vec3 (16.0f, 0.0f, 0.0f));
	const Ent b = blastTarget (mid - glm::vec3 (16.0f, 0.0f, 0.0f));
	g.self = bomb;
	qc::T_RadiusDamage (bomb, p, blastDamage, Ent ());
	g.self = self0;
	g.other = other0;
	const float lossA = targetHealth - a->health, lossB = targetHealth - b->health;
	Con_Printf ("sysaudit_test: blast: the trigger_explosions took %g and %g, IsExplosionDamage after %g\n",
	            lossA,
	            lossB,
	            g.IsExplosionDamage);
	check (lossA > 0.0f && lossB > 0.0f, "blast: both trigger_explosions in one explosion are hurt");
	check (g.IsExplosionDamage == 0.0f, "blast: IsExplosionDamage is down once the blast is over");
	// impactsound: two things hit in one frame each sound once (was: the first hit in the world only); the same thing
	// hit again that frame does not (a shotgun's pellets on one wall: one sound)
	const Ent hitA = bi::spawn (), hitB = bi::spawn (); // (fresh: nothing hit them this frame)
	const bool soundA = qc::VR_ImpactSound_Due (hitA, 1.0f) != 0.0f;
	const bool soundB = qc::VR_ImpactSound_Due (hitB, 1.0f) != 0.0f;
	const bool againA = qc::VR_ImpactSound_Due (hitA, 1.0f) != 0.0f;
	bi::remove (hitA);
	bi::remove (hitB);

	// statue: Rogue's stone knight (a knight's death, spawnflags 2) bleeds for no hit and is stone to every hit's
	// effects (it was armour to the nails' blood puffs); a living knight stays armour and bleeds
	const Ent statue = bi::spawn (), knight = bi::spawn ();
	const Ent both[2] = {statue, knight};
	for (const Ent k : both)
	{
		k.set (&qfields::classname, Str::engine ("monster_knight"));
		k.set (&qfields::flags, 32.0f); // FL_MONSTER
		k.set (&qfields::th_die, game::Fn (g.knight_die));
		k.set (&qfields::model, Str::engine ("progs/knight.mdl"));
	}
	statue.set (&qfields::spawnflags, 2.0f);
	const float mStatue = qc::VR_MaterialOf (statue), mKnight = qc::VR_MaterialOf (knight);
	check (mStatue == 1.0f && qc::VR_Material_Fleshy (mStatue) == 0.0f && qc::VR_Hit_TargetBleeds (statue) == 0.0f,
	       va ("statue: a stone knight is stone (material %g) and bleeds for no hit", mStatue));
	check (mKnight == 6.0f && qc::VR_Hit_TargetBleeds (knight) != 0.0f,
	       va ("statue: a living knight is armour (material %g) and bleeds", mKnight));
	bi::remove (statue);
	bi::remove (knight);
	check (soundA && soundB && !againA,
	       "impactsound: two things hit in one frame each make their sound, the first one hit again that frame not");
	bi::remove (a);
	bi::remove (b);
	bi::remove (bomb);
	qc::VR_Test_Verdict ();
}
} // namespace qc

#endif
