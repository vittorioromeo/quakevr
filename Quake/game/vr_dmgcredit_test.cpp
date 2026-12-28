// vr_dmgcredit_test.cpp -- the game code of QuakeC's vr_dmgcredit_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/rogue.h"
#include "decls/vr_ad.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_dmgcredit_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int attack_finished = 475;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DCTest_Wid = 19792;
constexpr int VR_DCTest_Flags = 19793;
constexpr int VR_DCTest_Name = 19794;
constexpr int VR_DCTest_Expect = 19795;
constexpr int VR_DCTest_Last = 19796;
constexpr int VR_DCTest_Available = 19797;
constexpr int VR_DCTest_TargetPain = 19798;
constexpr int VR_DCTest_TargetDie = 19799;
constexpr int VR_DCTest_ClearShots = 19800;
constexpr int VR_DCTest_Place = 19801;
constexpr int VR_DCTest_Fire = 19802;
constexpr int VR_DCTest_Hit = 19803;
constexpr int VR_DCTest_Think = 19804;
constexpr int VR_DCTest_Frame = 19805;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ad_defender_s_shotgun {71107}; // "AD defender's shotgun"
constexpr game::StrImm ad_grenade_soldier_s_launcher {71105}; // "AD grenade soldier's launcher"
constexpr game::StrImm ad_plasma_rifle {71106}; // "AD plasma rifle"
constexpr game::StrImm ad_rocket_soldier_s_launcher {71104}; // "AD rocket soldier's launcher"
constexpr game::StrImm by_s_credited_g_s_nl {71113}; // " (by %s): credited %g: %s\n"
constexpr game::StrImm dmgcredit {71115}; // "dmgcredit"
constexpr game::StrImm dmgcredit_s_not_there_skipped_nl {71114}; // "dmgcredit: %s: not there, skipped\n"
constexpr game::StrImm dmgcredit_s_own_g_s_last {71112}; // "dmgcredit: %s: own %g %s, last %g %s"
constexpr game::StrImm dmgcredit_s_pass_g_muzzle_v {71111}; // "dmgcredit: %s pass %g: muzzle %v aim %v target %v, clip %..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_s_rifle {58099}; // "enforcer's rifle"
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm grunt_s_shotgun {71103}; // "grunt's shotgun"
constexpr game::StrImm hit {53771}; // "hit"
constexpr game::StrImm laser_cannon {71100}; // "laser cannon"
constexpr game::StrImm lava_nails {54060}; // "lava nails"
constexpr game::StrImm lava_super_nails {71101}; // "lava super nails"
constexpr game::StrImm lightning {55236}; // "lightning"
constexpr game::StrImm multi_grenades {71102}; // "multi grenades"
constexpr game::StrImm multi_rockets {54061}; // "multi rockets"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nails {54057}; // "nails"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm plasma {53560}; // "plasma"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm proximity_grenade {54682}; // "proximity grenade"
constexpr game::StrImm refused {60959}; // "refused"
constexpr game::StrImm rocket {53558}; // "rocket"
constexpr game::StrImm shotgun {58864}; // "shotgun"
constexpr game::StrImm super_nails {58868}; // "super nails"
constexpr game::StrImm super_shotgun {58865}; // "super shotgun"
constexpr game::StrImm thrown_axe {71108}; // "thrown axe"
constexpr game::StrImm thrown_laser_cannon {71109}; // "thrown laser cannon"
constexpr game::StrImm vr_dmgcredit_target {71110}; // "vr_dmgcredit_target"
constexpr game::StrImm vr_dmgcredit_test {51937}; // "vr_dmgcredit_test"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_dmgcredit_test.qc:31
float VR_DCTest_Wid (float i)
{
	const FnFrame frame (fnum::VR_DCTest_Wid);
	if (i == 0.0f)
	{
		return WID_SHOTGUN;
	}
	if (i == 1.0f)
	{
		return WID_SUPER_SHOTGUN;
	}
	if (i == 2.0f)
	{
		return WID_NAILGUN;
	}
	if (i == 3.0f)
	{
		return WID_SUPER_NAILGUN;
	}
	if (i == 4.0f)
	{
		return WID_GRENADE_LAUNCHER;
	}
	if (i == 5.0f)
	{
		return WID_ROCKET_LAUNCHER;
	}
	if (i == 6.0f)
	{
		return WID_LIGHTNING;
	}
	if (i == 7.0f)
	{
		return WID_LASER_CANNON;
	}
	if (i == 8.0f)
	{
		return WID_PROXIMITY_GUN;
	}
	// lava nails
	if (i == 9.0f)
	{
		return WID_NAILGUN;
	}
	// lava super nails
	if (i == 10.0f)
	{
		return WID_SUPER_NAILGUN;
	}
	// multi grenades
	if (i == 11.0f)
	{
		return WID_GRENADE_LAUNCHER;
	}
	// multi rockets
	if (i == 12.0f)
	{
		return WID_ROCKET_LAUNCHER;
	}
	// plasma
	if (i == 13.0f)
	{
		return WID_LIGHTNING;
	}
	if (i == 14.0f)
	{
		return WID_GRUNTGUN;
	}
	if (i == 15.0f)
	{
		return WID_ENFRIFLE;
	}
	if (i == 16.0f)
	{
		return WID_ADROCKET;
	}
	if (i == 17.0f)
	{
		return WID_ADGRENADE;
	}
	if (i == 18.0f)
	{
		return WID_ADPLASMA;
	}
	if (i == 19.0f)
	{
		return WID_ADDEFENDER;
	}
	// thrown
	if (i == 20.0f)
	{
		return WID_AXE;
	}
	// thrown
	return WID_LASER_CANNON;
}

// vr_dmgcredit_test.qc:56
float VR_DCTest_Flags (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Flags);
	float ternary;
	// float(float i) VR_DCTest_Flags = { return (i >= 9 && i <= 13) ? QVR_WPNFLAG_USE_SECONDARY_AMMO : 0; };
	if ((i >= 9.0f) && (i <= 13.0f))
	{
		ternary = qk::QVR_WPNFLAG_USE_SECONDARY_AMMO;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_dmgcredit_test.qc:59
Str VR_DCTest_Name (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Name);
	if (i == 0.0f)
	{
		return qstr::shotgun;
	}
	if (i == 1.0f)
	{
		return qstr::super_shotgun;
	}
	if (i == 2.0f)
	{
		return qstr::nails;
	}
	if (i == 3.0f)
	{
		return qstr::super_nails;
	}
	if (i == 4.0f)
	{
		return qstr::grenade;
	}
	if (i == 5.0f)
	{
		return qstr::rocket;
	}
	if (i == 6.0f)
	{
		return qstr::lightning;
	}
	if (i == 7.0f)
	{
		return qstr::laser_cannon;
	}
	if (i == 8.0f)
	{
		return qstr::proximity_grenade;
	}
	if (i == 9.0f)
	{
		return qstr::lava_nails;
	}
	if (i == 10.0f)
	{
		return qstr::lava_super_nails;
	}
	if (i == 11.0f)
	{
		return qstr::multi_grenades;
	}
	if (i == 12.0f)
	{
		return qstr::multi_rockets;
	}
	if (i == 13.0f)
	{
		return qstr::plasma;
	}
	if (i == 14.0f)
	{
		return qstr::grunt_s_shotgun;
	}
	if (i == 15.0f)
	{
		return qstr::enforcer_s_rifle;
	}
	if (i == 16.0f)
	{
		return qstr::ad_rocket_soldier_s_launcher;
	}
	if (i == 17.0f)
	{
		return qstr::ad_grenade_soldier_s_launcher;
	}
	if (i == 18.0f)
	{
		return qstr::ad_plasma_rifle;
	}
	if (i == 19.0f)
	{
		return qstr::ad_defender_s_shotgun;
	}
	if (i == 20.0f)
	{
		return qstr::thrown_axe;
	}
	return qstr::thrown_laser_cannon;
}

// vr_dmgcredit_test.qc:85
float VR_DCTest_Expect (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Expect);
	float wid = qc::VR_DCTest_Wid (i);
	if ((wid == WID_SHOTGUN) || (wid == WID_GRUNTGUN))
	{
		return qk::IT_SHOTGUN;
	}
	if ((wid == WID_SUPER_SHOTGUN) || (wid == WID_ADDEFENDER))
	{
		return qk::IT_SUPER_SHOTGUN;
	}
	if (wid == WID_NAILGUN)
	{
		return qk::IT_NAILGUN;
	}
	if (wid == WID_SUPER_NAILGUN)
	{
		return qk::IT_SUPER_NAILGUN;
	}
	if ((wid == WID_GRENADE_LAUNCHER) || (wid == WID_PROXIMITY_GUN) || (wid == WID_ADGRENADE))
	{
		return qk::IT_GRENADE_LAUNCHER;
	}
	if ((wid == WID_ROCKET_LAUNCHER) || (wid == WID_ADROCKET))
	{
		return qk::IT_ROCKET_LAUNCHER;
	}
	if ((wid == WID_LIGHTNING) || (wid == WID_ADPLASMA))
	{
		return qk::IT_LIGHTNING;
	}
	if ((wid == WID_LASER_CANNON) || (wid == WID_ENFRIFLE))
	{
		return qk::IT_LASER_CANNON;
	}
	return qk::IT_AXE;
}

// vr_dmgcredit_test.qc:99
float VR_DCTest_Last (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Last);
	// float(float i) VR_DCTest_Last = { return VR_DCTest_Expect(i) == IT_AXE ? IT_SHOTGUN : IT_AXE; };
	if (qc::VR_DCTest_Expect (i) == qk::IT_AXE)
	{
		return qk::IT_SHOTGUN;
	}
	return qk::IT_AXE;
}

// vr_dmgcredit_test.qc:103
float VR_DCTest_Available (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Available);
	if (!QI (G->vr_pack_refreshed))
	{
		qc::VR_Pack_Refresh ();
	}
	if ((i == 9.0f) || (i == 10.0f))
	{
		return G->vr_have_lava;
	}
	if (i == 12.0f)
	{
		return G->vr_have_multirockets;
	}
	if (i == 13.0f)
	{
		return G->vr_have_plasma;
	}
	return qc::VR_Pack_WeaponAvailable (qc::VR_DCTest_Wid (i));
}

// vr_dmgcredit_test.qc:112
void VR_DCTest_TargetPain (Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_TargetPain);
	G->vr_dctest_hit = 1.0f;
	G->vr_dctest_by = E (G->damage_inflictor)->classname;
}

// vr_dmgcredit_test.qc:116
void VR_DCTest_TargetDie (Ent self)
{
	const FnFrame frame (fnum::VR_DCTest_TargetDie);
	// void() VR_DCTest_TargetDie = { self.health = 100000; };
	self.set (&qfields::health, 100000.0f);
}

// vr_dmgcredit_test.qc:120
void VR_DCTest_ClearShots (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_ClearShots);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int n = bi::nextent (Ent (e)).ofs ();
		// if(e.owner == p && e.touch && e.touch != SUB_Null &&!(e.flags & FL_CLIENT) &&
		int t1 = E (e)->touch.num ();
		if ((E (e)->owner == p) && QF (t1) && (E (e)->touch != game::Fn (fnum::SUB_Null)) &&
		    !(float)((int)E (e)->flags & (int)qk::FL_CLIENT) &&
		    ((E (e)->movetype == qk::MOVETYPE_FLYMISSILE) || (E (e)->movetype == qk::MOVETYPE_BOUNCE) ||
		     (E (e)->movetype == qk::MOVETYPE_FLY) || (E (e)->movetype == qk::MOVETYPE_TOSS) ||
		     (E (e)->movetype == qk::MOVETYPE_BOUNCEMISSILE)))
		{
			bi::remove (Ent (e));
		}
		e = n;
	}
}

// vr_dmgcredit_test.qc:137
void VR_DCTest_Place (Ent self, float xDist, float xItems)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Place);
	int t = G->vr_dctest_target.ofs ();
	if (t == G->world.ofs ())
	{
		t = bi::spawn ().ofs ();
		Ent (t).set (&qfields::classname, qstr::vr_dmgcredit_target);
		Ent (t).set (&qfields::solid, qk::SOLID_SLIDEBOX);
		Ent (t).set (&qfields::movetype, qk::MOVETYPE_NONE);
		Ent (t).set (&qfields::takedamage, qk::DAMAGE_AIM);
		Ent (t).set (&qfields::th_pain, game::Fn (fnum::VR_DCTest_TargetPain));
		Ent (t).set (&qfields::th_die, game::Fn (fnum::VR_DCTest_TargetDie));
		bi::setmodel (Ent (t), qstr::progs_player_mdl);
		bi::setsize (Ent (t), glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
		G->vr_dctest_target = Ent (t);
	}
	Ent (t).set (&qfields::health, 100000.0f);
	// (not a monster: the monsters' hooks would want its AI)
	Ent (t).set (&qfields::flags, qk::FL_SPECIFICDAMAGE);
	Ent (t).set (&qfields::items, xItems);
	// vector from = VRGetMuzzlePos(cVR_MainHand);
	glm::vec3 from = (self->muzzlepos * 1.0f) + (self->offmuzzlepos * 0.0f);
	glm::vec3 dir = qc::VRGetWeaponFireRotFwd (self, qk::cVR_MainHand);
	// (no monsters; short of the wall or floor it points at)
	bi::traceline (from, from + (dir * (xDist + 40.0f)), 1.0f, self);
	glm::vec3 v3 = dir * qbi::max_ (48.0f, ((xDist + 40.0f) * G->trace_fraction) - 40.0f);
	bi::setorigin (Ent (t), (from + v3) - glm::vec3 (0.0f, 0.0f, 4.0f));
}

// vr_dmgcredit_test.qc:163
void VR_DCTest_Fire (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Fire);
	float t0;
	float h = qk::cVR_MainHand;
	float wid = qc::VR_DCTest_Wid (i);
	if (i >= 20.0f)
	{
		glm::vec3 dir = qc::VRGetWeaponFireRotFwd (game::self (), h);
		t0 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (wid)).bits ();
		glm::vec3 v4 = (E (G->self)->muzzlepos * float (h != qk::cVR_OffHand)) +
		               (E (G->self)->offmuzzlepos * float (h == qk::cVR_OffHand));
		bi::vectoangles (dir);
		glm::vec3 v3 = dir * 700.0f;
		glm::vec3 v5 = QV (OFS_RETURN);
		float t90 = qc::WeaponIdToThrowDamage (wid);
		F (54559) = 0.0f;
		F (54562) = 1.0f;
		F (54605) = t90;
		QCALL (qc::CreateThrownWeapon, G->self, wid, 0.0f, t0, v4, v5, v3, glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	if (qc::VR_IsADGun (wid) != 0.0f)
	{
		qc::VR_ADGun_Ensure (wid);
	}
	qc::VR_WeaponUtil_EntAddWeapon (G->self, wid);
	t0 = qc::VR_DCTest_Flags (i);
	float t91 = qc::WeaponIdToBaseClipSize (wid);
	qc::VRGiveEntWeapon (G->self, h, wid, t0, t91);
	game::self ().set (&qfields::ammo_cells, 100.0f);
	game::self ().set (&qfields::ammo_rockets, 100.0f);
	game::self ().set (&qfields::ammo_nails, 100.0f);
	game::self ().set (&qfields::ammo_shells, 100.0f);
	game::self ().set (&qfields::ammo_plasma, 100.0f);
	game::self ().set (&qfields::ammo_multi_rockets, 100.0f);
	game::self ().set (&qfields::ammo_lava_nails, 100.0f);
	qc::W_SetCurrentAmmoFor (game::self (), h);
	qc::VRSetAttackFinished (game::self (), h, 0.0f);
	// if(wid == WID_GRUNTGUN || wid == WID_ENFRIFLE || VR_IsADGun(wid)) { VR_EnemyGun_Attack(h, wid, 0, &self.attack_finished); }
	if ((wid == 15.0f) || (wid == 16.0f) || qc::VR_IsADGun (wid))
	{
		t0 = QF (QCPP_ADDRESS (G->self, fld::attack_finished, 645003));
		qc::VR_EnemyGun_Attack (h, wid, 0.0f, QI (t0));
		return;
	}
	if (i == 0.0f)
	{
		qc::W_FireShotgun (h);
		return;
	}
	if (i == 1.0f)
	{
		qc::W_FireSuperShotgun (h);
		return;
	}
	if (i == 2.0f)
	{
		qc::W_FireSpikes (h, 0.0f);
		return;
	}
	if (i == 3.0f)
	{
		qc::W_FireSuperSpikes (h);
		return;
	}
	if (i == 4.0f)
	{
		qc::W_FireGrenade (h);
		return;
	}
	if (i == 5.0f)
	{
		qc::W_FireRocket (h);
		return;
	}
	if (i == 6.0f)
	{
		qc::W_FireLightning (h);
		return;
	}
	// (its trigger held: it fires only then)
	if (i == 7.0f)
	{
		float trigger = E (G->self)->button0;
		game::self ().set (&qfields::button0, 1.0f);
		qc::HIP_FireLaser (game::self (), h, 0.0f);
		game::self ().set (&qfields::button0, trigger);
		return;
	}
	if (i == 8.0f)
	{
		qc::W_FireProximityGrenade (h);
		return;
	}
	if (i == 9.0f)
	{
		qc::W_FireLavaSpikes (game::self (), h, 0.0f);
		return;
	}
	if (i == 10.0f)
	{
		qc::W_FireSuperLavaSpikes (game::self (), h);
		return;
	}
	if (i == 11.0f)
	{
		qc::W_FireMultiGrenade (game::self (), h);
		return;
	}
	if (i == 12.0f)
	{
		qc::W_FireMultiRocket (game::self (), h);
		return;
	}
	if (i == 13.0f)
	{
		qc::W_FirePlasma (h);
	}
}

// vr_dmgcredit_test.qc:203
Str VR_DCTest_Hit (float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Hit);
	int ternary;
	// string(float b) VR_DCTest_Hit = { return b ? "hit" : "refused"; };
	if (b != 0.0f)
	{
		ternary = qstr::hit.id ();
		return Str (ternary);
	}
	ternary = qstr::refused.id ();
	return Str (ternary);
}

// vr_dmgcredit_test.qc:206
void VR_DCTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Think);
	float t0;
	int p = G->vr_dctest_player.ofs ();
	int oldSelf = G->self.ofs ();
	float i = G->vr_dctest_index;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// (where it started, a blast's push undone; the hands there by the next tick)
	if (G->vr_dctest_ticks == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_dctest_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VR_DCTest_ClearShots (Ent (p));
	}
	else if (G->vr_dctest_ticks == 1.0f)
	{
		G->self = Ent (p);
		float wid = qc::VR_DCTest_Wid (i);
		float dist = 120.0f;
		if ((wid == WID_ROCKET_LAUNCHER) || (wid == WID_ADROCKET))
		{
			dist = 200.0f;
		}
		else
		{
			if ((wid == WID_GRENADE_LAUNCHER) || (wid == WID_ADGRENADE) || (wid == WID_PROXIMITY_GUN))
			{
				dist = 72.0f;
			}
		}
		float ternary = G->vr_dctest_pass != 0.0f ? qc::VR_DCTest_Last (i) : qc::VR_DCTest_Expect (i);
		qc::VR_DCTest_Place (game::self (), dist, ternary);
		// (the last blow another weapon's)
		Ent (p).set (&qfields::damage_weapon, qc::VR_DCTest_Last (i));
		G->vr_dctest_hit = 0.0f;
		// (what struck it in either pass)
		if (!QI (G->vr_dctest_pass))
		{
			G->vr_dctest_by = qstr::empty;
		}
		float clip = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand);
		qc::VR_DCTest_Fire (i);
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			// vr_dctest_pass, VRGetMuzzlePos(cVR_MainHand), VRGetWeaponFireRotFwd(cVR_MainHand),
			t0 = qc::VR_DCTest_Name (i).bits ();
			glm::vec3 v4 = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
			// vr_dctest_target.origin, clip, VRGetEntWeaponClip(p, cVR_MainHand)));
			glm::vec3 v3 = qc::VRGetWeaponFireRotFwd (game::self (), 1.0f);
			float t90 = qc::VRGetEntWeaponClip (Ent (p), 1.0f);
			bi::dprint (bi::sprintf (qstr::dmgcredit_s_pass_g_muzzle_v,
			                         t0,
			                         G->vr_dctest_pass,
			                         v4,
			                         v3,
			                         E (G->vr_dctest_target)->origin,
			                         clip,
			                         t90));
		}
		G->self = Ent (oldSelf);
	}
	G->vr_dctest_ticks = G->vr_dctest_ticks + 1.0f;
	// (3 s: a grenade's fuse)
	if (G->vr_dctest_ticks < 30.0f)
	{
		return;
	}
	G->vr_dctest_ticks = 0.0f;
	if (G->vr_dctest_pass == 0.0f)
	{
		G->vr_dctest_ownhit = G->vr_dctest_hit;
		G->vr_dctest_pass = 1.0f;
		return;
	}
	float own = qc::VR_DCTest_Expect (i);
	float last = qc::VR_DCTest_Last (i);
	// (-1: neither or both: not one weapon)
	float credited = -1.0f;
	if (G->vr_dctest_ownhit && (!G->vr_dctest_hit))
	{
		credited = own;
	}
	else if ((!G->vr_dctest_ownhit) && G->vr_dctest_hit)
	{
		credited = last;
	}
	else if ((!G->vr_dctest_ownhit) && (!G->vr_dctest_hit))
	{
		credited = 0.0f;
	}
	float ok = credited == own;
	t0 = qc::VR_DCTest_Name (i).bits ();
	int t1 = QI (qc::VR_DCTest_Hit (G->vr_dctest_ownhit).bits ());
	bi::bprint (
	    bi::sprintf (qstr::dmgcredit_s_own_g_s_last, t0, own, t1, last, qc::VR_DCTest_Hit (G->vr_dctest_hit).bits ()));
	bi::bprint (
	    bi::sprintf (qstr::by_s_credited_g_s_nl, G->vr_dctest_by, credited, ok != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
	qc::VR_Test_Count (ok);
	G->vr_dctest_pass = 0.0f;
	G->vr_dctest_index = G->vr_dctest_index + 1.0f;
	while (frame.turn ())
	{
		t0 = G->vr_dctest_index < G->vr_dctest_end;
		if (QI (t0))
		{
			t1 = QI (!qc::VR_DCTest_Available (G->vr_dctest_index));
		}
		if (!(t0 && QF (t1)))
			break;
		bi::bprint (bi::sprintf (qstr::dmgcredit_s_not_there_skipped_nl, qc::VR_DCTest_Name (G->vr_dctest_index).bits ()));
		G->vr_dctest_index = G->vr_dctest_index + 1.0f;
	}
	if (G->vr_dctest_index >= G->vr_dctest_end)
	{
		qc::VR_Test_Verdict ();
		qc::VR_DCTest_ClearShots (Ent (p));
		Ent (p).set (&qfields::flags,
		             (E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE)) + G->vr_dctest_godmode);
		bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_dctest_grip).bits ())));
		bi::remove (G->vr_dctest_target);
		G->vr_dctest_target = G->world;
		bi::remove (G->self);
	}
}

// vr_dmgcredit_test.qc:282
void VR_DCTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Frame);
	float ask = qbi::cvar_hget (G->cvarh_vr_dmgcredit_test);
	if (!QI (ask))
	{
		return;
	}
	bi::cvar_set (qstr::vr_dmgcredit_test, qstr::n0);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	G->vr_dctest_player = Ent (p);
	G->vr_dctest_ticks = 0.0f;
	G->vr_dctest_pass = 0.0f;
	qc::VR_Test_BeginFlags (qstr::dmgcredit, qk::VR_TEST_LOUD);
	G->vr_dctest_index = 0.0f;
	G->vr_dctest_end = qk::VR_DCTEST_COUNT;
	// if(ask >= 100 && ask < 100 + VR_DCTEST_COUNT) // (one weapon's)
	if ((ask >= 100.0f) && (ask < 122.0f))
	{
		G->vr_dctest_index = ask - 100.0f;
		G->vr_dctest_end = G->vr_dctest_index + 1.0f;
	}
	if (!QI (qc::VR_DCTest_Available (G->vr_dctest_index)))
	{
		bi::bprint (bi::sprintf (qstr::dmgcredit_s_not_there_skipped_nl, qc::VR_DCTest_Name (G->vr_dctest_index).bits ()));
		return;
	}
	G->vr_dctest_home = E (p)->origin;
	G->vr_dctest_godmode = (float)((int)E (p)->flags & (int)qk::FL_GODMODE);
	G->vr_dctest_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
	bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
	// (the blasts at the target: the player unhurt)
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	int d = bi::spawn ().ofs ();
	Ent (d).set (&qfields::classname, qstr::vr_dmgcredit_test);
	Ent (d).set (&qfields::think, game::Fn (fnum::VR_DCTest_Think));
	Ent (d).set (&qfields::nextthink, G->time + 0.100000001f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
