// vr_systhrow_test.cpp -- vr_systems_test 60 (archive/ROUND26.md, "systhrow"): the systems audit's thrown-things items, synchronous
// (one server frame), its entities removed after. Any map, any open floor; vr_carry_slam 1.
//   strike    (sysauditB top 3, Props 3) one strike for every thrown, flung or dropped thing (VR_Thrown_Strike): a thrown
//             prop into a grunt hurts and staggers it (a real throw never staggered); a thrown gun into a barrel splinters
//             it, no blood; a thrown gun at a grunt's head hits the head zone; a flung barrel hurts a shootable button
//             (flung things hurt only monsters, players and crates), no blood off it
//   npcthrow  (Thrown 9) a barrel thrown by a grunt (VR_Carry_Throw by it) hurts what it hits (a player's throws only)
//   handsvel  (Thrown 5) the two-hand throw's velocity: both hands averaged, times the mult; one hand its own
//   foethrow  (Thrown 8) never thrown by mass is its monster group's (a tarbaby, a scourge: never; a dog: by mass); the
//             hands' speed launches a thrown grunt faster than the push alone
//   slam      (Props 5) the overhead slam takes a breakable prop heavy enough (an explosive barrel, not a crate), never a
//             gib
//   mag       (Reloading 10) a magazine landing hard sounds (slow: not); thrown into a grunt it hurts a little (the strike)
// Written on game_ent.h. A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_systhrow_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

// the functions' numbers (their game_table.cpp lines)
namespace fnum
{
constexpr int barrel_explode = 2417;
} // namespace fnum

#ifdef QVR_TESTS

namespace
{
using game::Ent;
using game::Str;
namespace bi = game::bi;

constexpr float damageYes = 1.0f; // DAMAGE_YES
constexpr float solidBbox = 2.0f; // SOLID_BBOX
constexpr float widShotgun = 4.0f;
constexpr float widNailgun = 6.0f;
constexpr float regionHead = 1.0f; // VR_REGION_HEAD
constexpr float throwSpeed = 800.0f; // u/s: well over every thrown thing's hit speed

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

int strikes ()
{
	return qc::VR_Thrown_StrikeLast ().count;
}

// A shootable box at `at` (a button's or AD glass's stand-in: takes damage, no monster, no material of its own).
Ent shootable (const glm::vec3& at)
{
	const Ent t = bi::spawn ();
	t.set (&qfields::classname, Str::engine ("func_button"));
	t.set (&qfields::solid, solidBbox);
	t.set (&qfields::takedamage, damageYes);
	t.set (&qfields::health, 5000.0f);
	bi::setsize (t, glm::vec3 (-8.0f), glm::vec3 (8.0f));
	bi::setorigin (t, at);
	return t;
}

Ent barrel (const glm::vec3& at)
{
	const Ent b = bi::spawn ();
	bi::setorigin (b, at);
	qc::vr_barrel (b);
	return b;
}

Ent grunt (const glm::vec3& at)
{
	const Ent g = qc::VR_Test_Spawn (Ent (), 0.0f, at, 180.0f);
	if (g)
	{
		g.set (&qfields::health, 5000.0f); // (not killed: each hit read off its health)
		g.set (&qfields::takedamage, 2.0f); // DAMAGE_AIM (its start, walkmonster_start_go, comes a think later)
	}
	return g;
}

// `thing` (self) touching `targ` (other) at `speed` u/s along `dir`, from `at`.
void aim (Ent thing, const glm::vec3& at, const glm::vec3& dir, float speed)
{
	bi::setorigin (thing, at);
	thing.set (&qfields::velocity, dir * speed);
}
} // namespace

namespace qc
{
void VR_SysThrowTest_Start ()
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const Ent self0 = game::self (), other0 = game::other ();
	qc::VR_Test_BeginFlags (Str::engine ("systhrow_test"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	const Ent p = qc::VR_Player ();
	if (!p)
	{
		check (false, "a player in the game");
		qc::VR_Test_Verdict ();
		return;
	}
	const float m2u = qc::VRMetersToUnits ();
	const glm::vec3 base = p->origin + glm::vec3 (0.0f, 0.0f, 8.0f);
	const glm::vec3 east (1.0f, 0.0f, 0.0f);
	const Ent gA = grunt (base + glm::vec3 (160.0f, 0.0f, 0.0f));
	const Ent gB = grunt (base + glm::vec3 (0.0f, 160.0f, 0.0f));
	const Ent target = barrel (base + glm::vec3 (-160.0f, 0.0f, 0.0f));
	const Ent button = shootable (base + glm::vec3 (0.0f, -160.0f, 0.0f));
	check (gA && gB && target, "strike: two grunts and a barrel spawned");
	if (!(gA && gB && target))
	{
		qc::VR_Test_Verdict ();
		return;
	}

	// strike 1: a thrown barrel into grunt A hurts and staggers it (VR_SolidProp_Impact)
	{
		const Ent b = barrel (base + glm::vec3 (100.0f, 0.0f, 40.0f));
		bi::setorigin (b, gA->origin - east * 40.0f);
		g.self = p;
		qc::VR_Carry_Throw (p, b, east * throwSpeed * 4.0f); // (a throw, not a toss: over the missile speed)
		b.set (&qfields::velocity, east * throwSpeed);
		const int n0 = strikes ();
		const float h0 = gA->health;
		g.self = b;
		g.other = gA;
		qc::VR_SolidProp_Impact (throwSpeed / m2u);
		const ThrownStrikeNote& s = qc::VR_Thrown_StrikeLast ();
		Con_Printf (
		    "systhrow_test: strike: thrown barrel into a grunt: strikes %d, %g damage, staggered %d, strike %g (hit speed %g, "
		    "takedamage %g, health %g, throwhit %g)\n",
		    strikes () - n0,
		    h0 - gA->health,
		    s.staggered,
		    s.dmg,
		    qc::VR_Thrown_HitSpeed (b),
		    gA->takedamage,
		    gA->health,
		    b->throwhit);
		check (strikes () == n0 + 1 && s.targ == gA.ofs () && gA->health < h0 && s.staggered,
		       "strike: a thrown barrel hurts and staggers a grunt (one strike)");
		bi::remove (b);
	}
	// strike 2: a thrown shotgun into the barrel: wood, splinters, no blood (forcegrabbable_touch)
	const Ent gun = bi::spawn ();
	gun.set (&qfields::classname, Str::engine ("thrown_weapon"));
	gun.set (&qfields::weapon, widShotgun);
	bi::setmodel (gun, qc::WeaponIdToModel (widShotgun, 0.0f));
	gun.set (&qfields::solid, solidBbox);
	bi::setsize (gun, glm::vec3 (-2.0f), glm::vec3 (2.0f));
	qc::SetThrownWeaponDealDamage (gun, 1.0f);
	qc::SetThrownWeaponBaseDamage (gun, 20.0f);
	const auto throwGun = [&] (Ent targ, const glm::vec3& at, const glm::vec3& dir)
	{
		aim (gun, at, dir, throwSpeed);
		gun.set (&qfields::throwhit, 0.0f);
		gun.set (&qfields::owner, p);
		gun.set (&qfields::solid, solidBbox);
		g.self = gun;
		g.other = targ;
		qc::forcegrabbable_touch ();
	};
	{
		const float blood0 = g.vr_blood_sent, splinters0 = g.vr_splinters_sent;
		const int n0 = strikes ();
		throwGun (target, target->origin + east * 30.0f, -east);
		const ThrownStrikeNote& s = qc::VR_Thrown_StrikeLast ();
		Con_Printf ("systhrow_test: strike: thrown gun into a barrel: strikes %d, material %g, blood %g, splinters %g\n",
		            strikes () - n0,
		            s.mat,
		            g.vr_blood_sent - blood0,
		            g.vr_splinters_sent - splinters0);
		check (strikes () == n0 + 1 && s.mat == 4.0f && g.vr_blood_sent == blood0 && g.vr_splinters_sent > splinters0,
		       "strike: a thrown gun into a barrel splinters it, no blood");
	}
	// strike 3: a thrown gun at grunt B's head: the head zone
	{
		const glm::vec3 zone = qc::VR_FoeGrab_HeadZone (gB); // (forward, up, radius: its head off its origin)
		const glm::vec3 head = gB->origin + glm::vec3 (-zone.x, 0.0f, zone.y); // (it faces west: yaw 180)
		const int n0 = strikes ();
		throwGun (gB, head, glm::vec3 (0.0f, 1.0f, 0.0f));
		const ThrownStrikeNote& s = qc::VR_Thrown_StrikeLast ();
		Con_Printf ("systhrow_test: strike: thrown gun at a grunt's head: zone %g\n", s.zone);
		check (strikes () == n0 + 1 && s.zone == regionHead, "strike: a thrown gun at a grunt's head hits the head zone");
	}
	bi::remove (gun);
	// strike 4: a flung barrel (a blast's) into a shootable button hurts it, no blood (VR_Prop_Flung)
	{
		const Ent b = barrel (base + glm::vec3 (0.0f, -100.0f, 40.0f));
		aim (b, button->origin + glm::vec3 (0.0f, 40.0f, 0.0f), glm::vec3 (0.0f, -1.0f, 0.0f), throwSpeed);
		b.set (&qfields::throwhit, 1.0f);
		b.set (&qfields::vr_impulse_by, p);
		b.set (&qfields::vr_impulse_t, g.time);
		const float blood0 = g.vr_blood_sent, h0 = button->health;
		g.self = b;
		g.other = button;
		const float hit = qc::VR_Prop_Flung (throwSpeed, throwSpeed, 0.0f);
		const ThrownStrikeNote& s = qc::VR_Thrown_StrikeLast ();
		Con_Printf ("systhrow_test: strike: flung barrel into a button: hit %g, %g damage, material %g\n",
		            hit,
		            h0 - button->health,
		            s.mat);
		check (hit != 0.0f && button->health < h0 && g.vr_blood_sent == blood0 && s.mat != 5.0f,
		       "strike: a flung barrel hurts a shootable button, no blood off it");
		bi::remove (b);
	}

	// npcthrow: grunt A throws a barrel at the button: it hurts it
	{
		const Ent b = barrel (base + glm::vec3 (0.0f, -100.0f, 40.0f));
		bi::setorigin (b, button->origin + glm::vec3 (0.0f, 40.0f, 0.0f));
		g.self = gA;
		qc::VR_Carry_Throw (gA, b, glm::vec3 (0.0f, -throwSpeed * 4.0f, 0.0f)); // (a throw, not a toss: over the missile speed)
		b.set (&qfields::velocity, glm::vec3 (0.0f, -throwSpeed, 0.0f));
		const int n0 = strikes ();
		const float h0 = button->health;
		g.self = b;
		g.other = button;
		qc::VR_SolidProp_Impact (throwSpeed / m2u);
		Con_Printf ("systhrow_test: npcthrow: owner %s, strikes %d, %g damage\n",
		            b->owner == gA ? "the grunt" : "other",
		            strikes () - n0,
		            h0 - button->health);
		check (strikes () == n0 + 1 && button->health < h0, "npcthrow: a barrel thrown by a grunt hurts what it hits");
		bi::remove (b);
	}

	// handsvel: both hands averaged times the mult; one hand its own
	{
		const glm::vec3 hv = p->handthrowvel, ov = p->offhandthrowvel, hf = p->handthrowflick, of = p->offhandthrowflick;
		p.set (&qfields::handthrowvel, glm::vec3 (2.0f, 0.0f, 0.0f));
		p.set (&qfields::offhandthrowvel, glm::vec3 (0.0f, 4.0f, 0.0f));
		p.set (&qfields::handthrowflick, glm::vec3 (0.0f, 0.0f, 2.0f));
		p.set (&qfields::offhandthrowflick, glm::vec3 (0.0f, 0.0f, 4.0f));
		glm::vec3 flick2, flick1;
		const glm::vec3 two = qc::VR_Throw_HandsVel (p, 1.0f, 2.0f, 1.5f, flick2);
		const glm::vec3 one = qc::VR_Throw_HandsVel (p, 0.0f, 1.0f, 1.5f, flick1);
		Con_Printf ("systhrow_test: handsvel: two %g %g %g flick %g, one %g %g %g flick %g\n",
		            two.x,
		            two.y,
		            two.z,
		            flick2.z,
		            one.x,
		            one.y,
		            one.z,
		            flick1.z);
		check (two == glm::vec3 (1.5f, 3.0f, 0.0f) && flick2.z == 4.5f && one == glm::vec3 (0.0f, 4.0f, 0.0f) &&
		           flick1.z == 4.0f,
		       "handsvel: two hands averaged times the mult, one hand its own");
		p.set (&qfields::handthrowvel, hv);
		p.set (&qfields::offhandthrowvel, ov);
		p.set (&qfields::handthrowflick, hf);
		p.set (&qfields::offhandthrowflick, of);
	}

	// foethrow: never by mass is the monster group's; the hands' speed launches it
	{
		const Ent tar = bi::spawn (), scourge = bi::spawn (), dog = bi::spawn ();
		tar.set (&qfields::classname, Str::engine ("monster_tarbaby"));
		scourge.set (&qfields::classname, Str::engine ("monster_scourge"));
		dog.set (&qfields::classname, Str::engine ("monster_dog"));
		const float tTar = qc::VR_FoeGrab_ThrowMassTier (tar), tScourge = qc::VR_FoeGrab_ThrowMassTier (scourge),
		            tDog = qc::VR_FoeGrab_ThrowMassTier (dog);
		Con_Printf ("systhrow_test: foethrow: by mass tiers: tarbaby %g, scourge %g, dog %g\n", tTar, tScourge, tDog);
		check (tTar == 2.0f && tScourge == 2.0f && tDog < 2.0f,
		       "foethrow: never thrown by its group (tarbaby, scourge), a dog by mass");
		bi::remove (tar);
		bi::remove (scourge);
		bi::remove (dog);
		// (the launch, VR_FoeGrab_Throw's: the ragdoll takes it at once, so read off the helper)
		const glm::vec3 vSlow = qc::VR_FoeGrab_LaunchVel (90.0f, 0.0f), vFast = qc::VR_FoeGrab_LaunchVel (90.0f, 40.0f);
		const float sSlow = qbi::vlen (glm::vec3 (vSlow.x, vSlow.y, 0.0f)),
		            sFast = qbi::vlen (glm::vec3 (vFast.x, vFast.y, 0.0f));
		Con_Printf ("systhrow_test: foethrow: launch %.0f u/s (no hands) vs %.0f (40 m/s hands), towards y %.2f\n",
		            sSlow,
		            sFast,
		            vFast.y / qbi::max_ (1.0f, sFast));
		check (sSlow > 0.0f && sFast > sSlow * 1.5f && vFast.y > 0.99f * sFast && vFast.z == vSlow.z,
		       "foethrow: the hands' speed launches a thrown foe along the throw faster than the push");
	}

	// slam: an explosive barrel (not a crate) heavy enough is slammed; a gib never
	{
		const Ent box = barrel (base + glm::vec3 (0.0f, 0.0f, 64.0f));
		box.set (&qfields::vr_cratekind, 0.0f);
		box.set (&qfields::th_die, game::Fn (game::Fn (fnum::barrel_explode)));
		const Ent gib = barrel (base + glm::vec3 (0.0f, 0.0f, 96.0f));
		gib.set (&qfields::vr_cratekind, 0.0f);
		gib.set (&qfields::vr_gib, 1.0f);
		const Ent both[2] = {box, gib};
		for (const Ent e : both)
		{
			e.set (&qfields::vr_slam_armed, g.time + 1.0f);
			qc::VR_Crate_SlamReleased (e, 2.0f);
		}
		Con_Printf ("systhrow_test: slam: explosive barrel kind %g slammed %d, gib slammed %d\n",
		            qc::VR_Prop_Kind (box),
		            box->vr_slam_thrown != 0.0f,
		            gib->vr_slam_thrown != 0.0f);
		check (box->vr_slam_thrown != 0.0f && gib->vr_slam_thrown == 0.0f,
		       "slam: an explosive barrel (no crate) is slammed overhead, a gib never");
		bi::remove (box);
		bi::remove (gib);
	}

	// mag: a nailgun magazine landing hard sounds, slow not; thrown into grunt B it hurts it a little
	{
		const Ent mFast = qc::VR_Reload_MakeRound (widNailgun,
		                                           qc::WeaponIdToAmmoId (widNailgun, 0.0f),
		                                           10.0f,
		                                           gB->origin,
		                                           glm::vec3 (0.0f));
		const Ent mSlow = qc::VR_Reload_MakeRound (widNailgun,
		                                           qc::WeaponIdToAmmoId (widNailgun, 0.0f),
		                                           10.0f,
		                                           gB->origin,
		                                           glm::vec3 (0.0f));
		// its landing sounds (its tink time taken) when hard, not when slow
		g.other = gB;
		qc::VR_Reload_Impact (mSlow, 0.5f);
		qc::VR_Reload_Impact (mFast, 8.0f);
		const bool slowSilent = mSlow->vr_ammo_tink != g.time, fastSounds = mFast->vr_ammo_tink == g.time;
		// thrown into grunt B (VR_Carry_Throw by you, its touch: forcegrabbable_touch): a small hit, the one strike
		const Ent mThrown = mSlow;
		bi::setorigin (mThrown, gB->origin - glm::vec3 (0.0f, 24.0f, 0.0f));
		g.self = p;
		qc::VR_Carry_Throw (p, mThrown, glm::vec3 (0.0f, 14.0f * m2u, 0.0f));
		const int n0 = strikes ();
		const float h0 = gB->health;
		g.self = mThrown;
		g.other = gB;
		qc::forcegrabbable_touch ();
		Con_Printf ("systhrow_test: mag: landing sounds slow %d fast %d; thrown into a grunt: strikes %d, %g damage\n",
		            !slowSilent,
		            fastSounds,
		            strikes () - n0,
		            h0 - gB->health);
		check (slowSilent && fastSounds, "mag: a magazine landing hard sounds, slow not");
		check (strikes () == n0 + 1 && gB->health < h0 && h0 - gB->health <= 10.0f,
		       "mag: a magazine thrown into a grunt hurts it a little (the one strike)");
		bi::remove (mFast);
		bi::remove (mSlow);
	}

	g.self = self0;
	g.other = other0;
	bi::remove (gA);
	bi::remove (gB);
	bi::remove (target);
	bi::remove (button);
	qc::VR_Test_Verdict ();
}
} // namespace qc

#endif
