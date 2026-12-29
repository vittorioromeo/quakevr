// vr_sysprefs_test.cpp -- vr_systems_test 86 (systests, 2026-12-04: the tests sysprefs/sysprefs2 left out; archive
// notes in docs/vr-port/archive/ROUND26.md, "systests"). Any map with room ahead of the player (vrtesthall), god and notarget.
//   throwmult (part B Thrown 10) VR_Thrown_Damage of a thrown shotgun and of a barrel at one speed: each multiplier
//             scales its own kind only (vr_weapon_throw_damage_mult the weapon, vr_prop_throw_damage_mult the prop).
//   drawngate (part A Armed 2) an armed grunt spawned ahead, waited for until this machine has drawn its gun
//             (the client's draw record), then one shot's hand set (VR_AG_SetHand): single player (svs.maxclients 1) runs the
//             drawn line's gate (the shot counted, vr_ag_all_shots); a listen server (more slots, a client joined:
//             mp_test.py sysgate) does not: no shot counted, no drawn turn applied (vr_ag_dm_turn 0), the hand along
//             the AI's line, though this host's view drew the gun.
// Runs over frames (VR_SysPrefsTest_Frame, from VR_SysTest_Frame) and ends on its verdict line
// "sysprefs_test: N passed, M failed"; the gun not drawn within drawnGiveUp seconds of game time is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_sysprefs_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr/vr_hitreact.hpp"

#include <cstdio>

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;

using game::Ent;
using game::Str;

constexpr float widShotgun = 4.0f; // WID_SHOTGUN
constexpr float throwSpeed = 900.0f; // u/s: over every thrown thing's hit speed
constexpr float drawnGiveUp = 6.0f; // s of game time for the grunt's gun to be drawn here
constexpr float gruntDist = 160.0f; // units ahead of the player
constexpr float solidBbox = 2.0f; // SOLID_BBOX

enum class Step
{
	Idle,
	Waiting, // asked: until the first client is in the game (its verdict lines are broadcast)
	Drawing, // the grunt spawned: until its gun is drawn here
};

struct SysPrefsTest
{
	Step step = Step::Idle;
	float started = 0.0f;
	int player = 0, grunt = 0;
	float mockFastWas = 0.0f;
};
SysPrefsTest spt; // the test running (not saved: a test's own)

float absf (float v)
{
	return v < 0.0f ? -v : v;
}

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void setCvar (const char* name, float v)
{
	char buf[32];
	snprintf (buf, sizeof (buf), "%g", v);
	bi::cvar_set (Str::engine (name), Str::engine (buf));
}

// A tuning constant set (bi::tune_set: no cvar).
void setTune (const char* name, float v)
{
	char buf[32];
	snprintf (buf, sizeof (buf), "%g", v);
	bi::tune_set (Str::engine (name), Str::engine (buf));
}

// VR_Thrown_Damage of `e` at throwSpeed with the two multipliers set.
float damageWith (Ent e, float weaponMult, float propMult)
{
	setTune ("vr_weapon_throw_damage_mult", weaponMult);
	setTune ("vr_prop_throw_damage_mult", propMult);
	return qc::VR_Thrown_Damage (e, throwSpeed);
}

void throwMults (Ent p)
{
	QCPP_VM ();
	const float weaponWas = qvr::vr_weapon_throw_damage_mult.value;
	const float propWas = qvr::vr_prop_throw_damage_mult.value;
	const glm::vec3 at = p->origin + glm::vec3 (0.0f, 0.0f, 256.0f); // (out of the way: removed this frame)
	const Ent gun = bi::spawn ();
	gun.set (&qfields::classname, Str::engine ("thrown_weapon"));
	gun.set (&qfields::weapon, widShotgun);
	bi::setmodel (gun, qc::WeaponIdToModel (widShotgun, 0.0f));
	gun.set (&qfields::solid, solidBbox);
	bi::setsize (gun, glm::vec3 (-2.0f), glm::vec3 (2.0f));
	bi::setorigin (gun, at);
	qc::SetThrownWeaponDealDamage (gun, 1.0f);
	qc::SetThrownWeaponBaseDamage (gun, 20.0f);
	const Ent barrel = bi::spawn ();
	bi::setorigin (barrel, at + glm::vec3 (64.0f, 0.0f, 0.0f));
	qc::vr_barrel (barrel);
	qc::SetThrownWeaponDealDamage (barrel, 1.0f); // (as VR_Carry_Throw marks a thrown prop: vr_carry_throw_damage's)
	qc::SetThrownWeaponBaseDamage (barrel, qvr::vr_carry_throw_damage.value);

	const float gun1 = damageWith (gun, 1.0f, 1.0f), barrel1 = damageWith (barrel, 1.0f, 1.0f);
	const float gunW = damageWith (gun, 2.0f, 1.0f), barrelW = damageWith (barrel, 2.0f, 1.0f);
	const float gunP = damageWith (gun, 1.0f, 2.0f), barrelP = damageWith (barrel, 1.0f, 2.0f);
	Con_Printf ("sysprefs_test: throwmult: gun %g, x2 weapons %g, x2 props %g; barrel %g, x2 weapons %g, x2 props %g\n",
	            gun1,
	            gunW,
	            gunP,
	            barrel1,
	            barrelW,
	            barrelP);
	check (gun1 > 0.0f && barrel1 > 0.0f, "throwmult: a thrown gun and a thrown barrel hurt at both multipliers 1");
	check (absf (gunW - 2.0f * gun1) <= 1.0f && barrelW == barrel1,
	       "throwmult: vr_weapon_throw_damage_mult 2 doubles the thrown gun's damage, the barrel's unchanged");
	check (gunP == gun1 && absf (barrelP - 2.0f * barrel1) <= 1.0f,
	       "throwmult: vr_prop_throw_damage_mult 2 doubles the thrown barrel's damage, the gun's unchanged");
	setTune ("vr_weapon_throw_damage_mult", weaponWas);
	setTune ("vr_prop_throw_damage_mult", propWas);
	bi::remove (gun);
	bi::remove (barrel);
}

void finish ()
{
	const Ent g (spt.grunt);
	if (spt.grunt && !g.ed ()->free)
	{
		qc::VR_AGT_Remove (g);
		bi::remove (g);
	}
	setCvar ("vr_mock_fast", spt.mockFastWas);
	spt = SysPrefsTest {};
	qc::VR_Test_Verdict ();
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("sysprefs_test"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	spt.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (spt.player);
	throwMults (p);
	// drawngate: an armed grunt ahead (the armed humanoid tests' own spawn), drawn (vr_mock_fast 2 draws nothing)
	spt.mockFastWas = qvr::vr_mock_fast.value;
	if (spt.mockFastWas >= 2.0f)
	{
		setCvar ("vr_mock_fast", 1.0f);
	}
	G->vr_agt_player = p;
	G->vr_agt_weapon2 = 0.0f;
	spt.grunt = qc::VR_AGT_Spawn (widShotgun, gruntDist).ofs ();
	spt.started = G->time;
	spt.step = Step::Drawing;
}

// The gun drawn here: one shot's hand set as VR_AG_Fire sets it (its line straight at the player).
void drawnGate ()
{
	QCPP_VM ();
	const Ent g (spt.grunt), p (spt.player);
	const Ent prop = g->vr_ag_prop;
	const glm::vec3 avail = bi::weapondrawnpose (prop, 0.0f, 21.0f); // (the drawn turn there is to apply)
	const glm::vec3 dir = qbi::normalize (p->origin - prop->origin);
	const float all0 = G->vr_ag_all_shots;
	const float shotOnWas = G->vr_ag_shot_on;
	G->vr_ag_shot_on = 0.0f; // (no aim error's measure: VR_AG_SetHand's own test lines)
	{
		const game::SelfScope selfScope (g);
		qc::VR_AG_SetHand (prop, dir);
	}
	G->vr_ag_shot_on = shotOnWas;
	const float counted = G->vr_ag_all_shots - all0;
	const float turned = G->vr_ag_dm_turn;
	glm::vec3 aiRot = qc::VR_AG_Angles (dir);
	aiRot.x = -aiRot.x;
	const glm::vec3 rot = g->handrot;
	const bool alongAi = absf (rot.x - aiRot.x) < 0.01f && absf (rot.y - aiRot.y) < 0.01f;
	int joined = 0;
	for (int i = 0; i < svs.maxclients; i++)
	{
		joined += svs.clients[i].active ? 1 : 0;
	}
	Con_Printf ("sysprefs_test: drawngate: %d slots, %d joined; drawn turn there %.2f deg, applied %.2f; shots counted %g\n",
	            svs.maxclients,
	            joined,
	            qbi::vlen (avail),
	            turned,
	            counted);
	if (svs.maxclients <= 1)
	{
		check (counted == 1.0f && (qbi::vlen (avail) <= 0.01f || turned > 0.0f),
		       "drawngate: single player: the shot runs vr_agrunt_shot_drawn's drawn line (counted, the turn applied)");
	}
	else
	{
		check (joined >= 2 && counted == 0.0f && turned == 0.0f && alongAi,
		       "drawngate: a listen server with a client: no drawn turn applied, the hand along the AI's line");
	}
}
} // namespace

namespace qc
{
void VR_SysPrefsTest_Start ()
{
	QCPP_VM ();
	spt = SysPrefsTest {};
	spt.started = G->time;
	spt.step = Step::Waiting;
}

void VR_SysPrefsTest_Frame ()
{
	QCPP_VM ();
	if (spt.step == Step::Idle)
	{
		return;
	}
	if (spt.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			begin ();
		}
		else if (G->time > spt.started + drawnGiveUp)
		{
			spt = SysPrefsTest {};
			Con_Printf ("sysprefs_test: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent g (spt.grunt);
	if (!spt.grunt || g.ed ()->free || g->health <= 0.0f)
	{
		check (false, "drawngate: the armed grunt spawned and alive");
		finish ();
		return;
	}
	const Ent prop = g->vr_ag_prop;
	// Observe the host's actual render independently. The server must never consume this pose in multiplayer.
	glm::vec3 at, forward, up;
	if (prop && qvr::hitreact::drawnWeapon (NUM_FOR_EDICT (prop.ed ()), at, forward, up))
	{
		if (svs.maxclients > 1)
			check (qveq (bi::weapondrawnpose (prop, 0.0f, 30.0f), glm::vec3 (0.0f)),
			       "drawngate: multiplayer gameplay cannot read the host's drawn weapon frame");
		drawnGate ();
		finish ();
		return;
	}
	if (G->time > spt.started + drawnGiveUp)
	{
		check (false, "drawngate: timed out: the grunt's gun never drawn here");
		finish ();
	}
}
} // namespace qc

#endif
