// vr_sysaudit_test.cpp -- vr_systems_test 52: the systems audit's fixes (archive/ROUND26.md, "sysaudit") that game code alone can
// check, synchronous (one server frame), its entities removed after. Any map, any open floor.
//   blast   one explosion (T_RadiusDamage) by the player with two trigger_explosion targets in it: both are hurt (the
//           global IsExplosionDamage was cleared by the first victim, so a trigger_explosion after it took nothing),
//           and the flag is down once the blast is over (it stayed up when a victim went past T_DamageDeal: AD's, and
//           the next bullet counted as a blast)
//   impactsound (sysaudit2) two things hit in one frame each make their impact sound; one hit again that frame not
//   statue  (sysaudit2) a Rogue stone knight is stone and bleeds for no hit (one rule: VR_Hit_Statue); a knight armour
//   (sysdmg, the 1.2 damage items)
//   flags     a burn is fire, damage over time, no impulse, bloodless; the laser sears (fire, no blood); the world's hit
//             is the environment's; a burn and the world's move nothing; a monster's own blow is a body blow, its burn not
//   bleed     the player bleeds for no fall, drowning, lava (the world's) nor a burn's tick; a shot from a monster does
//   copper    a Copper monster (Copper's T_Damage: its cu_th_pain) hit by the player runs our hooks (gore, wounds: it
//             bled) after Copper's damage
//   chain     a box the player shot counts for him (VR_Instigator) a while, then for itself
//   kill      T_Kill kills outright as a hit's kill does (Killed: the monsters' count)
//   credit    every weapon id has a credit row; the player's punch credits no gun, a gun's butt that gun
//   adbreak   an AD wooden func_breakable is wood, not a shootable brush's metal
//   teeth     a thrown prop on a grunt's face counts as a blunt face hit (when a humanoid with a face is in the map)
// Written on game_ent.h. A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_sysaudit_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "game_consts.h"
#include "vr_dmgflags.h"
#include "console.h"

// the functions' numbers (their game_table.cpp lines)
namespace fnum
{
constexpr int SUB_Null = 879;
constexpr int knight_die = 5601;
} // namespace fnum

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
// sysdmg: the damage items (systems audit A Damage 1/2/4/5/11/12/13/14, Armed 11, top 6)
void sysdmgCases (QG_VIEW& g, const Ent p)
{
	const Ent self0 = game::self ();
	// flags
	const Ent burn = bi::spawn (), laser = bi::spawn (), brute = bi::spawn ();
	burn.set (&qfields::classname, Str::engine ("vr_burn"));
	laser.set (&qfields::model, Str::engine ("progs/laser.mdl"));
	brute.set (&qfields::flags, qk::FL_MONSTER);
	const int fb = qc::VR_Hit_InflictorFlags (burn), fl = qc::VR_Hit_InflictorFlags (laser);
	const int fw = qc::VR_Hit_InflictorFlags (g.world);
	Con_Printf ("sysaudit_test: flags: burn %d, laser %d, world %d\n", fb, fl, fw);
	const int burnWant = dmgf::fire | dmgf::dot | dmgf::noImpulse | dmgf::bloodless;
	check ((fb & burnWant) == burnWant, "flags: a burn is fire, damage over time, no impulse, bloodless");
	check ((fl & dmgf::fire) && (fl & dmgf::bloodless) && !(fl & dmgf::noImpulse), "flags: the laser sears: fire, no blood");
	check ((fw & dmgf::env) && (fw & dmgf::bloodless), "flags: the world's hit is the environment's, bloodless");
	check (qc::VR_Hit_NoImpulse (burn) && qc::VR_Hit_NoImpulse (g.world) && !qc::VR_Hit_NoImpulse (laser),
	       "flags: a burn's tick and the world's move nothing, a laser does");
	check (qc::VR_Hit_BodyBlow (p, brute, brute) && !qc::VR_Hit_BodyBlow (p, burn, brute) && !qc::VR_Hit_BodyBlow (p, p, p),
	       "flags: a monster's own blow is a body blow (any monster); its burn and a player's are not");
	// bleed
	check (qc::VR_Hit_Bleeds (g.world, g.world) == 0.0f && qc::VR_Hit_Bleeds (burn, brute) == 0.0f &&
	           qc::VR_Hit_Bleeds (laser, brute) == 0.0f && qc::VR_Hit_Bleeds (brute, brute) != 0.0f,
	       "bleed: no blood for the world's (fall, drowning, lava), a burn's tick nor the laser; a monster's blow bleeds");

	// copper: a monster run by Copper's code (its cu_th_pain), hit by the player through our T_Damage
	const Ent cu = bi::spawn ();
	cu.set (&qfields::classname, Str::engine ("monster_army"));
	cu.set (&qfields::flags, qk::FL_MONSTER);
	cu.set (&qfields::solid, solidBbox);
	cu.set (&qfields::takedamage, damageYes);
	cu.set (&qfields::health, targetHealth);
	cu.set (&qfields::max_health, targetHealth);
	cu.set (&qfields::model, Str::engine ("progs/soldier.mdl"));
	cu.set (&qfields::cu_th_pain, game::Fn (game::Fn (fnum::SUB_Null)));
	cu.set (&qfields::vr_bled_at, -1.0f);
	bi::setsize (cu, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	bi::setorigin (cu, p->origin + glm::vec3 (64.0f, 0.0f, 0.0f));
	const int cuHits0 = qc::VR_CU_PostHits ();
	qc::VR_Hit_Begin (0.0f, -1.0f, cu->origin, glm::vec3 (1.0f, 0.0f, 0.0f));
	g.self = p;
	qc::T_Damage (cu, p, p, 10.0f);
	g.self = self0;
	qc::VR_Hit_End ();
	Con_Printf ("sysaudit_test: copper: health %g, post-hits %d (were %d), bled at %g (time %g)\n",
	            cu->health,
	            qc::VR_CU_PostHits (),
	            cuHits0,
	            cu->vr_bled_at,
	            g.time);
	check (cu->health < targetHealth && qc::VR_CU_PostHits () == cuHits0 + 1 && cu->vr_bled_at == g.time,
	       "copper: a Copper monster hit runs our hooks after Copper's damage (it bled)");
	bi::remove (cu);

	// chain: a box he shot counts for him, until the credit runs out
	const Ent box = bi::spawn ();
	box.set (&qfields::solid, solidBbox);
	box.set (&qfields::takedamage, damageYes);
	box.set (&qfields::health, targetHealth);
	bi::setsize (box, glm::vec3 (-8.0f), glm::vec3 (8.0f));
	bi::setorigin (box, p->origin + glm::vec3 (0.0f, 64.0f, 0.0f));
	qc::T_Damage (box, p, p, 1.0f);
	const bool chainHis = qc::VR_Instigator (box) == p;
	box.set (&qfields::vr_impulse_t, g.time - 11.0f);
	const bool chainGone = qc::VR_Instigator (box) == box;
	check (chainHis && chainGone, "chain: a box he shot counts for him a while (VR_Instigator), then for itself");
	bi::remove (box);

	// kill: T_Kill kills as a hit's kill does
	const Ent doomed = bi::spawn ();
	doomed.set (&qfields::classname, Str::engine ("monster_army"));
	doomed.set (&qfields::flags, qk::FL_MONSTER);
	doomed.set (&qfields::takedamage, damageYes);
	doomed.set (&qfields::health, 50.0f);
	doomed.set (&qfields::th_die, game::Fn (game::Fn (fnum::SUB_Null)));
	doomed.set (&qfields::movetype, 4.0f); // MOVETYPE_STEP (a MOVETYPE_NONE thing dies as a barrel: no monster count)
	const float killed0 = g.killed_monsters;
	qc::T_Kill (doomed, p, p, 0.0f);
	check (doomed->health <= 0.0f && g.killed_monsters == killed0 + 1.0f,
	       va ("kill: T_Kill kills outright as a hit's kill does (health %g, monsters killed +%g)",
	           doomed->health,
	           g.killed_monsters - killed0));
	bi::remove (doomed);

	// credit: rows; the punch credits no gun, the gun's butt that gun
	check (qc::WeaponIdToDamageCredit (4.0f) == 1.0f && qc::WeaponIdToDamageCredit (26.0f) == 0.0f &&
	           qc::WeaponIdToDamageCredit (0.0f) == 0.0f,
	       "credit: the shotgun's row is IT_SHOTGUN, AD's pyro and the fist none");
	const float w0 = p->weapon, dw0 = p->damage_weapon;
	const Ent post = bi::spawn ();
	post.set (&qfields::solid, solidBbox);
	post.set (&qfields::takedamage, damageYes);
	post.set (&qfields::health, targetHealth);
	bi::setsize (post, glm::vec3 (-8.0f), glm::vec3 (8.0f));
	bi::setorigin (post, p->origin + glm::vec3 (0.0f, -64.0f, 0.0f));
	float credits[2] = {-1.0f, -1.0f};
	const float weapons[2] = {0.0f, 4.0f}; // WID_FIST, WID_SHOTGUN (its butt)
	for (int i = 0; i < 2; ++i)
	{
		p.set (&qfields::weapon, weapons[i]);
		p.set (&qfields::damage_weapon, 2.0f); // (the super shotgun's, as if shot last)
		qc::VR_Hit_Begin (dmgf::kindMelee, 1.0f, post->origin, glm::vec3 (0.0f, -1.0f, 0.0f));
		g.self = p;
		qc::T_Damage_VRMelee (post, p, p, 1.0f);
		g.self = self0;
		qc::VR_Hit_End ();
		credits[i] = p->damage_weapon;
	}
	p.set (&qfields::weapon, w0);
	p.set (&qfields::damage_weapon, dw0);
	bi::remove (post);
	check (credits[0] == 0.0f && credits[1] == 1.0f,
	       va ("credit: a punch credits no gun (%g), a shotgun's butt the shotgun (%g)", credits[0], credits[1]));

	// adbreak: an AD wooden func_breakable is wood (it was a shootable brush: metal)
	const Ent plank = bi::spawn ();
	plank.set (&qfields::solid, 4.0f); // SOLID_BSP
	plank.set (&qfields::ad_classgroup, 430.0f); // ad_CG_BREAKABLE
	plank.set (&qfields::ad_classtype, 7500.0f); // ad_CT_FUNCBREAK
	plank.set (&qfields::style, 2.0f); // ad_BTYPE_WOOD
	const float mPlank = qc::VR_MaterialOf (plank), metalPlank = qc::VR_Hit_Metal (plank);
	plank.set (&qfields::style, 4.0f); // ad_BTYPE_METAL
	const float mIron = qc::VR_MaterialOf (plank);
	check (mPlank == 4.0f && metalPlank == 0.0f && mIron == 3.0f,
	       va ("adbreak: an AD wooden breakable is wood (%g), not metal; its metal one metal (%g)", mPlank, mIron));
	bi::remove (plank);

	// teeth: a thrown prop on a humanoid's face (the map's first living one with a face, if any)
	Ent face {};
	for (Ent e = bi::nextent (g.world); e; e = bi::nextent (e))
	{
		if (((int)e->flags & (int)qk::FL_MONSTER) && e->health > 0.0f && qc::VR_Teeth_Humanoid (e) != 0.0f &&
		    qc::VR_Teeth_Mouth (e) != 0.0f)
		{
			face = e;
			break;
		}
	}
	if (!face)
	{
		Con_Printf ("sysaudit_test: teeth: no humanoid with a face in this map: not checked\n");
	}
	else
	{
		const glm::vec3 mouth = g.vr_teeth_mouth, dir = -g.vr_teeth_facing;
		const Ent rock = bi::spawn ();
		rock.set (&qfields::vr_gib, 1.0f); // (a thrown thing: VR_SmallGib_Kind's props, a blunt class)
		rock.set (&qfields::velocity, dir * 400.0f);
		bi::setorigin (rock, mouth - dir * 16.0f);
		const float h0 = face->health;
		face.set (&qfields::health, targetHealth);
		const int teeth0 = qc::VR_Teeth_BluntHits ();
		qc::VR_Hit_Begin (0.0f, -1.0f, mouth, dir);
		g.self = rock;
		qc::T_Damage (face, rock, p, 5.0f);
		g.self = self0;
		qc::VR_Hit_End ();
		face.set (&qfields::health, h0);
		bi::remove (rock);
		check (qc::VR_Teeth_BluntHits () == teeth0 + 1, "teeth: a thrown prop on a humanoid's face is a blunt face hit");
	}
	bi::remove (burn);
	bi::remove (laser);
	bi::remove (brute);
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
		k.set (&qfields::th_die, game::Fn (game::Fn (fnum::knight_die)));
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
	sysdmgCases (g, p);
	qc::VR_Test_Verdict ();
}
} // namespace qc

#endif
