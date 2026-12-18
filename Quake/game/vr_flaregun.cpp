// vr_flaregun.cpp -- the game code of QuakeC's vr_flaregun.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/rogue.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_flaregun.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity = 16;
constexpr int angles_y = 20;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int punchangle_x = 25;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FlareGun_Precache = 3962;
constexpr int VR_FlareGun_Barrels = 3963;
constexpr int VR_FlareGun_Skin = 3964;
constexpr int VR_FlareGun_Counter = 3965;
constexpr int VR_FlareGun_Muzzle = 3966;
constexpr int VR_Flare_Log = 3967;
constexpr int VR_Flare_Out = 3968;
constexpr int VR_Flare_Hiss = 3969;
constexpr int VR_Flare_Stick = 3970;
constexpr int VR_Flare_Drop = 3971;
constexpr int VR_Flare_Ignite = 3972;
constexpr int VR_Flare_Strike = 3973;
constexpr int VR_Flare_Touch = 3974;
constexpr int VR_Flare_Drift = 3975;
constexpr int VR_Flare_RagdollHit = 3976;
constexpr int VR_Flare_Think = 3977;
constexpr int VR_Flare_Launch = 3978;
constexpr int VR_Flare_Lit = 3979;
constexpr int W_FireFlareGun = 3980;
constexpr int VR_FlareGun_Attack = 3981;
constexpr int VR_FlareGun_HandFrame = 3982;
constexpr int VR_FlareGun_PlayerFrame = 3983;
constexpr int VR_FlareGun_Spawn = 3984;
constexpr int VR_FlareGun_OnCrate = 3985;
constexpr int weapon_flaregun = 3986;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_fire1_wav {55271}; // "ambience/fire1.wav"
constexpr game::StrImm bottom {58651}; // "bottom"
constexpr game::StrImm burnt_out {58522}; // "burnt out"
constexpr game::StrImm dead {54776}; // "dead"
constexpr game::StrImm drifts_down {58647}; // "drifts down"
constexpr game::StrImm flaregun_dry_click_hand_g_spent {58653}; // "flaregun: dry click, hand %g (spent)\n"
constexpr game::StrImm flaregun_flare_hit_s_g_health {58642}; // "flaregun: flare hit %s: %g (health %g)\n"
constexpr game::StrImm flaregun_flare_s_at_v_state {58636}; // "flaregun: flare %s at %v (state %g, burns %.1f s more)\n"
constexpr game::StrImm flaregun_hand_g_fired_its_s {58650}; // "flaregun: hand %g fired its %s barrel from %v at %v, %g l..."
constexpr game::StrImm flaregun_one_on_crate_g_at {58654}; // "flaregun: one on crate %g at %v\n"
constexpr game::StrImm gunclick_wav {54712}; // "gunclick.wav"
constexpr game::StrImm into_the_sky {58643}; // "into the sky"
constexpr game::StrImm knocked_down {58549}; // "knocked down"
constexpr game::StrImm lies_on_the_floor {58637}; // "lies on the floor"
constexpr game::StrImm met_s_s_ragdoll_s {58648}; // "met %s's ragdoll (%s)"
constexpr game::StrImm misc_explobox {55114}; // "misc_explobox"
constexpr game::StrImm misc_explobox2 {55115}; // "misc_explobox2"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm progs_v_flaregun_mdl {54145}; // "progs/v_flaregun.mdl"
constexpr game::StrImm progs_vr_flare_mdl {58634}; // "progs/vr_flare.mdl"
constexpr game::StrImm scale {58635}; // "scale"
constexpr game::StrImm set_off_an_explosive_box {58641}; // "set off an explosive box"
constexpr game::StrImm set_s_on_fire {58640}; // "set %s on fire"
constexpr game::StrImm stuck_in_a_wall {58638}; // "stuck in a wall"
constexpr game::StrImm top {58652}; // "top"
constexpr game::StrImm vr_flare {58510}; // "vr_flare"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_flaregun.qc:73
void VR_FlareGun_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlareGun_Precache);
	// precache_model("progs/v_flaregun.mdl");
	bi::precache_model (qstr::progs_v_flaregun_mdl);
	// precache_model("progs/vr_flare.mdl");
	bi::precache_model (qstr::progs_vr_flare_mdl);
	// precache_sound("weapons/grenade.wav");
	bi::precache_sound (qstr::weapons_grenade_wav);
	// precache_sound("weapons/sgun1.wav");
	bi::precache_sound (qstr::weapons_sgun1_wav);
	// precache_sound("ambience/fire1.wav");
	bi::precache_sound (qstr::ambience_fire1_wav);
	// precache_sound("gunclick.wav");
	bi::precache_sound (qstr::gunclick_wav);
	// precache_sound("misc/null.wav");
	bi::precache_sound (qstr::misc_null_wav);
	// };
}

// vr_flaregun.qc:84
float VR_FlareGun_Barrels ()
{
	const FnFrame frame (fnum::VR_FlareGun_Barrels);
	// float() VR_FlareGun_Barrels = { return 2; };
	return 2.0f;
}

// vr_flaregun.qc:87
float VR_FlareGun_Skin (float xClip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlareGun_Skin);
	float t0;
	// float(float xClip) VR_FlareGun_Skin = { return max(0, min(2, VR_FlareGun_Barrels() - xClip)); };
	t0 = qc::VR_FlareGun_Barrels () - xClip;
	return qbi::max_ (0.0f, qbi::min_ (2.0f, t0));
}

// vr_flaregun.qc:91
float VR_FlareGun_Counter (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlareGun_Counter);
	// if(VRGetWeapon(xHand) != WID_FLAREGUN)
	if (((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) != 30.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// VRSetAmmoCounter(xHand, VRGetWeaponClip(xHand));
	qc::VRSetAmmoCounter (self, xHand, qc::VRGetWeaponClip (self, xHand));
	// VRSetWeaponClipSize(xHand, 0);
	qc::VRSetWeaponClipSize (self, xHand, 0.0f);
	// return TRUE;
	return G->TRUE_;
}

// vr_flaregun.qc:105
glm::vec3 VR_FlareGun_Muzzle (Ent self, float xHand, float xBarrel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlareGun_Muzzle);
	float k, ternary;
	glm::vec3 m;
	// makevectors(VRGetWeaponFireRot(xHand));
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	// vector m = VRGetMuzzlePos(xHand);
	m = (self->muzzlepos * float (xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float (xHand == G->cVR_OffHand));
	// if(xBarrel > 0)
	if (xBarrel > 0.0f)
	{
		// float k = weaponvalue("progs/v_flaregun.mdl", "scale"); // (its Scale: quakevr/data/weapons.txt, slot 37)
		k = bi::weaponvalue (qstr::progs_v_flaregun_mdl, qstr::scale);
		// m = m - v_up * (VR_FLAREGUN_BARREL_GAP * (k > 0 ? k : 0.45));
		if (k > 0.0f)
		{
			ternary = k;
		}
		else
		{
			ternary = 0.449999988f;
		}
		m = m - (G->v_up * (G->VR_MELEE_WRIST_SWING_ * ternary));
	}
	// return m;
	return m;
}

// vr_flaregun.qc:121
void VR_Flare_Log (Ent f, game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_Log);
	float t0;
	// if(cvar_hget(cvarh_developer))
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// f.vr_flare_state, max(0, f.vr_flare_end - time)));
		F (OFS_RETURN) = qbi::max_ (0.0f, E (f)->vr_flare_end - G->time);
		bi::dprint (
		    bi::sprintf (qstr::flaregun_flare_s_at_v_state, xWhy, E (f)->origin, E (f)->vr_flare_state, F (OFS_RETURN)));
	}
	// };
}

// vr_flaregun.qc:132
void VR_Flare_Out (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_Out);
	// sound(f, CHAN_BODY, "misc/null.wav", 1, ATTN_IDLE);
	qc::sound (f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::misc_null_wav, 1.0f, G->VR_ATT_DAGGER_);
	// VR_Flare_Log(f, "burnt out");
	qc::VR_Flare_Log (f, qstr::burnt_out);
	// vr_fg_out = f;
	G->vr_fg_out = f;
	// vr_fg_out_at = time;
	G->vr_fg_out_at = G->time;
	// remove(f);
	bi::remove (f);
	// };
}

// vr_flaregun.qc:142
void VR_Flare_Hiss (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_Hiss);
	float ternary;
	// sound(f, CHAN_BODY, "ambience/fire1.wav", f.vr_flare_state == VR_FLARE_AIR ? 0.5 : 0.35, ATTN_IDLE);
	if (E (f)->vr_flare_state == G->VR_ATT_DAGGER_)
	{
		ternary = 0.5f;
	}
	else
	{
		ternary = 0.349999994f;
	}
	qc::sound (f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::ambience_fire1_wav, ternary, G->VR_ATT_DAGGER_);
	// };
}

// vr_flaregun.qc:149
void VR_Flare_Stick (Ent f, glm::vec3 n, glm::vec3 dir, float xKeepEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_Stick);
	int ternary;
	glm::vec3 a;
	// f.vr_flare_state = VR_FLARE_STUCK;
	f.set (&qfields::vr_flare_state, G->TRUE_);
	// f.movetype = MOVETYPE_NONE;
	f.set (&qfields::movetype, 0.0f);
	// f.solid = SOLID_NOT;
	f.set (&qfields::solid, 0.0f);
	// f.touch = SUB_Null;
	f.set (&qfields::touch, G->SUB_Null);
	// f.velocity = '0 0 0';
	f.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// f.avelocity = '0 0 0';
	f.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// f.skin = VR_FLARE_STUCK;
	f.set (&qfields::skin, G->TRUE_);
	// if(n_z > 0.7)
	if (n.z > 0.699999988f)
	{
		// vector a = vectoangles(dir);
		a = bi::vectoangles (dir);
		// f.angles = '0 0 0';
		f.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		// f.angles_y = a_y;
		QSETF (f, fld::angles_y, 269247, a.y);
		// setorigin(f, f.origin + n * 0.45);
		bi::setorigin (f, E (f)->origin + (n * 0.449999988f));
		// else
		// f.angles = vectoangles(normalize(n * 0.6 - dir * 0.4));
	}
	else
	{
		f.set (&qfields::angles, bi::vectoangles (qbi::normalize ((n * 0.600000024f) - (dir * 0.400000006f))));
		// setorigin(f, f.origin + n * 0.6);
		bi::setorigin (f, E (f)->origin + (n * 0.600000024f));
		// if(!xKeepEnd)
	}
	if (!QI (xKeepEnd))
	{
		// f.vr_flare_end = time + max(0.5, cvar_hget(cvarh_vr_flare_stick_time));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flare_stick_time);
		F (OFS_RETURN) = qbi::max_ (0.5f, F (OFS_RETURN));
		f.set (&qfields::vr_flare_end, G->time + F (OFS_RETURN));
	}
	// VR_Flare_Hiss(f);
	qc::VR_Flare_Hiss (f);
	// VR_Flare_Log(f, n_z > 0.7 ? "lies on the floor" : "stuck in a wall");
	if (n.z > 0.699999988f)
	{
		ternary = qstr::lies_on_the_floor.id ();
	}
	else
	{
		ternary = qstr::stuck_in_a_wall.id ();
	}
	qc::VR_Flare_Log (f, game::Str (ternary));
	// };
}

// vr_flaregun.qc:182
void VR_Flare_Drop (Ent f, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_Drop);
	glm::vec3 v;
	// f.vr_flare_state = VR_FLARE_FALLING;
	f.set (&qfields::vr_flare_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// f.movetype = MOVETYPE_TOSS;
	f.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// f.gravity = 1;
	f.set (&qfields::gravity, 1.0f);
	// f.owner = xFrom; // (it passes through what it dropped off)
	f.set (&qfields::owner, xFrom);
	// vector v = f.velocity * -0.08;
	v = E (f)->velocity * -0.0799999982f;
	// v_z = 40;
	v.z = 40.0f;
	// f.velocity = v;
	f.set (&qfields::velocity, v);
	// f.avelocity = randomVec(200);
	f.set (&qfields::avelocity, qc::randomVec (200.0f));
	// if(f.vr_flare_end < time + 1)
	if (E (f)->vr_flare_end < (G->time + 1.0f))
	{
		// f.vr_flare_end = time + max(0.5, cvar_hget(cvarh_vr_flare_stick_time));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flare_stick_time);
		F (OFS_RETURN) = qbi::max_ (0.5f, F (OFS_RETURN));
		f.set (&qfields::vr_flare_end, G->time + F (OFS_RETURN));
	}
	// };
}

// vr_flaregun.qc:199
void VR_Flare_Ignite (Ent f, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_Ignite);
	float t0;
	// if(cvar_hget(cvarh_vr_flare_burn) != 0 && VR_Burn_Can(e))
	t0 = qbi::cvar_hget (G->cvarh_vr_flare_burn) != 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Burn_Can (e);
	}
	if (t0 && F (OFS_RETURN))
	{
		// VR_Burn_Ignite(e, f.owner, f.origin, normalize(f.velocity), VR_BURN_NAIL);
		QSETV (OFS_RETURN, qbi::normalize (E (f)->velocity));
		qc::VR_Burn_Ignite (e, E (f)->owner, E (f)->origin, QV (OFS_RETURN), G->VR_ATT_DAGGER_);
		// if(e.burn_fire != world)
		if (E (e)->burn_fire != G->world)
		{
			// vr_fg_ignited++;
			G->vr_fg_ignited = G->vr_fg_ignited + 1.0f;
			// VR_Flare_Log(f, sprintf("set %s on fire", e.classname));
			bi::sprintf (qstr::set_s_on_fire, E (e)->classname.bits ());
			qc::VR_Flare_Log (f, game::Str (QI (F (OFS_RETURN))));
		}
		// };
	}
}

// vr_flaregun.qc:213
void VR_Flare_Strike (Ent f, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_Strike);
	float dmg, burn;
	int t1 = I (83937); // (read before written on a path: the VM's slot)
	int t0;
	// f.vr_flare_struck = TRUE;
	f.set (&qfields::vr_flare_struck, G->TRUE_);
	// vr_fg_hits++;
	G->vr_fg_hits = G->vr_fg_hits + 1.0f;
	// float dmg = VR_WpnDmg(f.owner, cvarh_vr_dmg_flaregun, 6);
	dmg = qc::VR_WpnDmg (E (f)->owner, G->cvarh_vr_dmg_flaregun, 6.0f);
	// float burn = cvar_hget(cvarh_vr_flare_burn) != 0;
	burn = qbi::cvar_hget (G->cvarh_vr_flare_burn) != 0.0f;
	// VR_Flare_Ignite(f, e); // (before its damage: a piece it lights burns, not bursts)
	qc::VR_Flare_Ignite (f, e);
	// if(burn && (e.th_die == barrel_explode || e.classname == "misc_explobox" || e.classname == "misc_explobox2"))
	t0 = QI (burn != 0.0f);
	if (t0)
	{
		t0 = QI (E (e)->th_die == G->barrel_explode);
		if (!t0)
		{
			t1 = QI (QCPP_SEQ (E (e)->classname, qstr::misc_explobox));
		}
		t0 = QI (QF (t0) || QF (t1));
		if (!t0)
		{
			t1 = QI (QCPP_SEQ (E (e)->classname, qstr::misc_explobox2));
		}
		t0 = QI (QF (t0) || QF (t1));
	}
	if (burn && QF (t0))
	{
		// dmg = max(dmg, e.health + 1); // (its burning flare in an explosive box: it goes off)
		dmg = qbi::max_ (dmg, E (e)->health + 1.0f);
		// vr_fg_booms++;
		G->vr_fg_booms = G->vr_fg_booms + 1.0f;
		// VR_Flare_Log(f, "set off an explosive box");
		qc::VR_Flare_Log (f, qstr::set_off_an_explosive_box);
	}
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f);
	if (t0)
	{
		// dprint(sprintf("flaregun: flare hit %s: %g (health %g)\n", e.classname, dmg, e.health));
		bi::dprint (bi::sprintf (qstr::flaregun_flare_hit_s_g_health, E (e)->classname.bits (), dmg, E (e)->health));
	}
	// entity os = self;
	// self = f; // (the inflictor's touch)
	const SelfScope selfScope (f);
	// if(T_Damage(e, f, f.owner, dmg))
	t0 = QI (qc::T_Damage (e, f, E (f)->owner, dmg) != 0.0f);
	if (t0)
	{
		// spawn_touchblood(dmg);
		qc::spawn_touchblood (game::self (), dmg);
	}
	// self = os;
	// };
}

// vr_flaregun.qc:239
void VR_Flare_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_Touch);
	const Ent self = game::self ();
	float t1 = F (77509); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 dir, n, ternary, v0;
	// if(VR_OwnerSpared(other))
	t0 = qc::VR_OwnerSpared (self, G->other) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER || self.vr_flare_state == VR_FLARE_STUCK)
	t0 = E (G->other)->solid == G->TRUE_;
	if (!QI (t0))
	{
		t1 = self->vr_flare_state == G->TRUE_;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (self->origin) == G->CONTENT_SKY_)
	{
		// VR_Flare_Log(self, "into the sky");
		qc::VR_Flare_Log (G->self, qstr::into_the_sky);
		// sound(self, CHAN_BODY, "misc/null.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::misc_null_wav, 1.0f, G->VR_ATT_DAGGER_);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// vector dir = normalize(self.velocity);
	dir = qbi::normalize (self->velocity);
	// if(dir == '0 0 0')
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// dir = '0 0 -1';
		dir = glm::vec3 (0.0f, 0.0f, -1.0f);
	}
	// if(other != world && (other.takedamage || VR_Burn_Can(other)) && !self.vr_flare_struck &&
	t0 = G->other != G->world;
	if (QI (t0))
	{
		t1 = E (G->other)->takedamage;
		if (!(t1 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Burn_Can (G->other);
		}
		t1 = t1 || F (OFS_RETURN);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !self->vr_flare_struck;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// self.vr_flare_state == VR_FLARE_FLYING)
		t1 = self->vr_flare_state == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// VR_Flare_Strike(self, other);
		qc::VR_Flare_Strike (G->self, G->other);
		// if(self)
		if (G->self)
		{
			// VR_Flare_Drop(self, other);
			qc::VR_Flare_Drop (G->self, G->other);
		}
		// return;
		return;
	}
	// if(other != world)
	if (G->other != G->world)
	{
		// if(self.vr_flare_state != VR_FLARE_FALLING || other.solid == SOLID_BSP)
		if (self->vr_flare_state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_ ||
		    E (G->other)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// VR_Flare_Drop(self, other);
			qc::VR_Flare_Drop (G->self, G->other);
		}
		// return;
		return;
	}
	// traceline(self.origin - dir * 8, self.origin + dir * 8, TRUE, self);
	v0 = self->origin - (dir * 8.0f);
	bi::traceline (v0, self->origin + (dir * 8.0f), G->TRUE_, G->self);
	// vector n = trace_fraction < 1 ? trace_plane_normal : -dir;
	if (G->trace_fraction < 1.0f)
	{
		ternary = G->trace_plane_normal;
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f) - dir;
	}
	n = ternary;
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// if(pointcontents(trace_endpos + dir) == CONTENT_SKY)
		if (bi::pointcontents (G->trace_endpos + dir) == G->CONTENT_SKY_)
		{
			// VR_Flare_Log(self, "into the sky");
			qc::VR_Flare_Log (G->self, qstr::into_the_sky);
			// sound(self, CHAN_BODY, "misc/null.wav", 1, ATTN_IDLE);
			qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::misc_null_wav, 1.0f, G->VR_ATT_DAGGER_);
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// setorigin(self, trace_endpos);
		bi::setorigin (G->self, G->trace_endpos);
	}
	// VR_Flare_Stick(self, n, dir, self.vr_flare_state != VR_FLARE_FLYING);
	qc::VR_Flare_Stick (G->self, n, dir, float (self->vr_flare_state != G->cVR_OffHand));
	// };
}

// vr_flaregun.qc:299
void VR_Flare_Drift (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_Drift);
	int t1;
	glm::vec3 v;
	// f.vr_flare_state = VR_FLARE_AIR;
	f.set (&qfields::vr_flare_state, G->VR_ATT_DAGGER_);
	// f.skin = VR_FLARE_AIR;
	f.set (&qfields::skin, G->VR_ATT_DAGGER_);
	// f.movetype = MOVETYPE_FLY;
	f.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// vector v = f.velocity * 0.05;
	v = E (f)->velocity * 0.0500000007f;
	// v_z = -max(1, cvar_hget(cvarh_vr_flare_air_fall));
	v.z = 0.0f - qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_flare_air_fall));
	// f.velocity = v;
	f.set (&qfields::velocity, v);
	// f.angles = '90 0 0'; // (its cap down: it hangs under its chute)
	f.set (&qfields::angles, glm::vec3 (90.0f, 0.0f, 0.0f));
	// f.angles_y = random() * 360;
	t1 = QI (qbi::random () * 360.0f);
	QSETF (f, fld::angles_y, 269549, QF (t1));
	// f.vr_flare_end = time + max(0.5, cvar_hget(cvarh_vr_flare_air_time));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flare_air_time);
	F (OFS_RETURN) = qbi::max_ (0.5f, F (OFS_RETURN));
	f.set (&qfields::vr_flare_end, G->time + F (OFS_RETURN));
	// VR_Flare_Hiss(f);
	qc::VR_Flare_Hiss (f);
	// VR_Flare_Log(f, "drifts down");
	qc::VR_Flare_Log (f, qstr::drifts_down);
	// };
}

// vr_flaregun.qc:318
float VR_Flare_RagdollHit (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_RagdollHit);
	float len, n, i, t1;
	int r, ternary, t0;
	glm::vec3 a, b, p;
	// vector a = f.vr_flare_last;
	a = E (f)->vr_flare_last;
	// vector b = f.origin;
	b = E (f)->origin;
	// f.vr_flare_last = b;
	f.set (&qfields::vr_flare_last, b);
	// float len = vlen(b - a);
	len = qbi::vlen (b - a);
	// if(len <= 0 || f.vr_flare_struck)
	t1 = E (f)->vr_flare_struck;
	if ((len <= 0.0f) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float n = ceil(len / 8);
	n = qbi::ceil (len / 8.0f);
	// for(float i = 1; i <= n; i++)
	i = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= n))
			break;
		// vector p = a + (b - a) * (i / n);
		p = a + ((b - a) * (i / n));
		// entity r = ragdollinbox(p - '4 4 4', p + '4 4 4', world);
		r = bi::ragdollinbox (p - glm::vec3 (4.0f, 4.0f, 4.0f), p + glm::vec3 (4.0f, 4.0f, 4.0f), G->world).ofs ();
		// while(r != world && (r == f.owner || !(r.flags & FL_MONSTER)))
		for (;;)
		{
			frame.loop ();
			t0 = QI (r != G->world.ofs ());
			if (t0)
			{
				t1 = r == E (f)->owner.ofs () || !(float)((int)E (r)->flags & (int)G->FL_MONSTER_);
			}
			if (!(QF (t0) && t1))
				break;
			// r = ragdollinbox(p - '4 4 4', p + '4 4 4', r);
			r = bi::ragdollinbox (p - glm::vec3 (4.0f, 4.0f, 4.0f), p + glm::vec3 (4.0f, 4.0f, 4.0f), Ent (r)).ofs ();
		}
		// }
		// if(r != world)
		if (r != G->world.ofs ())
		{
			// setorigin(f, p);
			bi::setorigin (f, p);
			// if(r.health > 0 && r.takedamage)
			if ((E (r)->health > 0.0f) && E (r)->takedamage)
			{
				// VR_Flare_Strike(f, r);
				qc::VR_Flare_Strike (f, Ent (r));
				// else
				// f.vr_flare_struck = TRUE;
			}
			else
			{
				f.set (&qfields::vr_flare_struck, G->TRUE_);
				// vr_fg_hits++;
				G->vr_fg_hits = G->vr_fg_hits + 1.0f;
				// VR_Flare_Ignite(f, r);
				qc::VR_Flare_Ignite (f, Ent (r));
				// VR_Flare_Log(f, sprintf("met %s's ragdoll (%s)", r.classname, r.health > 0 ? "knocked down" : "dead"));
			}
			if (E (r)->health > 0.0f)
			{
				ternary = qstr::knocked_down.id ();
			}
			else
			{
				ternary = qstr::dead.id ();
			}
			bi::sprintf (qstr::met_s_s_ragdoll_s, E (r)->classname.bits (), ternary);
			qc::VR_Flare_Log (f, game::Str (QI (F (OFS_RETURN))));
			// if(f)
			if (f)
			{
				// VR_Flare_Drop(f, r);
				qc::VR_Flare_Drop (f, Ent (r));
			}
			// return TRUE;
			return G->TRUE_;
		}
		// }
		i = i + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_flaregun.qc:361
void VR_Flare_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_Think);
	const Ent self = game::self ();
	float left, ternary, t, fall, t0;
	int t1;
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// if(time >= self.vr_flare_end)
	if (G->time >= self->vr_flare_end)
	{
		// VR_Flare_Out(self);
		qc::VR_Flare_Out (G->self);
		// return;
		return;
	}
	// float left = self.vr_flare_end - time;
	left = self->vr_flare_end - G->time;
	// self.alpha = left < VR_FLARE_FADE ? max(0.05, left / VR_FLARE_FADE) : 1;
	if (left < G->VR_MELEE_GUN_LAND_)
	{
		t0 = qbi::max_ (0.0500000007f, left / G->VR_MELEE_GUN_LAND_);
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	self.set (&qfields::alpha, ternary);
	// if(self.vr_flare_state == VR_FLARE_FLYING)
	if (self->vr_flare_state == G->cVR_OffHand)
	{
		// if(VR_Flare_RagdollHit(self))
		t0 = qc::VR_Flare_RagdollHit (G->self) != 0.0f;
		if (QI (t0))
		{
			// return;
			return;
		}
		// if(self.velocity != '0 0 0')
		if (qvne (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// self.angles = vectoangles(self.velocity);
			self.set (&qfields::angles, bi::vectoangles (self->velocity));
		}
		// if(self.vr_flare_up && self.velocity_z <= 0 && time - self.vr_flare_born > 0.2)
		t0 = self->vr_flare_up;
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (self->velocity.z <= 0.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI ((G->time - self->vr_flare_born) > 0.200000003f);
		}
		if (!(t0 && QF (t1)))
		{
			return;
		}
		// VR_Flare_Drift(self);
		qc::VR_Flare_Drift (G->self);
		// };
		return;
	}
	// else if(self.vr_flare_state == VR_FLARE_AIR)
	if (self->vr_flare_state == G->VR_ATT_DAGGER_)
	{
		// float t = time - self.vr_flare_born;
		t = G->time - self->vr_flare_born;
		// float fall = max(1, cvar_hget(cvarh_vr_flare_air_fall));
		fall = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_flare_air_fall));
		// self.velocity_x = self.velocity_x * 0.9 + sin(t * 1.3 + self.vr_flare_phase) * fall * 0.015; // (about 0.15 of its fall at most)
		t0 = self->velocity.x * 0.899999976f;
		t1 = QI (qbi::sin ((t * 1.29999995f) + self->vr_flare_phase) * fall);
		t0 = t0 + (QF (t1) * 0.0149999997f);
		QSETF (G->self, fld::velocity, 269727, t0);
		// self.velocity_y = self.velocity_y * 0.9 + cos(t * 1.1 + self.vr_flare_phase) * fall * 0.015;
		t0 = self->velocity.y * 0.899999976f;
		t1 = QI (qbi::cos ((t * 1.10000002f) + self->vr_flare_phase) * fall);
		t0 = t0 + (QF (t1) * 0.0149999997f);
		QSETF (G->self, fld::velocity_y, 269738, t0);
		// self.velocity_z = -fall;
		QSETF (G->self, fld::velocity_z, 269741, 0.0f - fall);
	}
	// };
}

// vr_flaregun.qc:399
Ent VR_Flare_Launch (Ent self, glm::vec3 xFrom, glm::vec3 xDir, float xSpeed, glm::vec3 xCarried)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_Launch);
	int f, t0;
	// entity f = spawn();
	f = bi::spawn ().ofs ();
	// f.classname = "vr_flare";
	Ent (f).set (&qfields::classname, qstr::vr_flare);
	// f.owner = self;
	Ent (f).set (&qfields::owner, self);
	// f.movetype = MOVETYPE_TOSS;
	Ent (f).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// f.solid = SOLID_BBOX;
	Ent (f).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// f.gravity = max(0.01, cvar_hget(cvarh_vr_flaregun_gravity));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flaregun_gravity);
	F (OFS_RETURN) = qbi::max_ (0.00999999978f, F (OFS_RETURN));
	Ent (f).set (&qfields::gravity, F (OFS_RETURN));
	// setmodel(f, "progs/vr_flare.mdl");
	bi::setmodel (Ent (f), qstr::progs_vr_flare_mdl);
	// setsize(f, '0 0 0', '0 0 0');
	bi::setsize (Ent (f), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(f, xFrom);
	bi::setorigin (Ent (f), xFrom);
	// f.vr_flare_last = xFrom;
	Ent (f).set (&qfields::vr_flare_last, xFrom);
	// f.velocity = xDir * xSpeed + xCarried;
	Ent (f).set (&qfields::velocity, (xDir * xSpeed) + xCarried);
	// f.angles = vectoangles(f.velocity);
	Ent (f).set (&qfields::angles, bi::vectoangles (E (f)->velocity));
	// f.touch = VR_Flare_Touch;
	Ent (f).set (&qfields::touch, G->VR_Flare_Touch);
	// f.think = VR_Flare_Think;
	Ent (f).set (&qfields::think, G->VR_Flare_Think);
	// f.nextthink = time + 0.05;
	Ent (f).set (&qfields::nextthink, G->time + 0.0500000007f);
	// f.vr_flare_state = VR_FLARE_FLYING;
	Ent (f).set (&qfields::vr_flare_state, 0.0f);
	// f.vr_flare_born = time;
	Ent (f).set (&qfields::vr_flare_born, G->time);
	// f.vr_flare_phase = random() * 6.28;
	t0 = QI (qbi::random () * 6.28000021f);
	Ent (f).set (&qfields::vr_flare_phase, QF (t0));
	// f.vr_flare_end = time + 10; // (still flying then: lost somewhere, out)
	Ent (f).set (&qfields::vr_flare_end, G->time + 10.0f);
	// f.vr_flare_up = xDir_z >= sin(max(0, cvar_hget(cvarh_vr_flare_air_pitch)) * 0.0174533);
	t0 = QI (xDir.z >= qbi::sin (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flare_air_pitch)) * 0.0174532998f));
	Ent (f).set (&qfields::vr_flare_up, QF (t0));
	// f.skin = VR_FLARE_FLYING;
	Ent (f).set (&qfields::skin, 0.0f);
	// VR_Proj_Mark(f); // (its move meets corpses, ragdolls knocked down or dead, gibs: they catch fire, as from a lava nail)
	qc::VR_Proj_Mark (Ent (f));
	// VR_Flare_Hiss(f);
	qc::VR_Flare_Hiss (Ent (f));
	// return f;
	return Ent (f);
}

// vr_flaregun.qc:429
float VR_Flare_Lit (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flare_Lit);
	float t1 = F (83937); // (read before written on a path: the VM's slot)
	float t0;
	// return f.vr_flare_state == VR_FLARE_STUCK && cvar_hget(cvarh_vr_flare_burn) != 0 &&
	t0 = E (f)->vr_flare_state == G->TRUE_;
	if (QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_flare_burn) != 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// time < f.vr_flare_end - VR_FLARE_FADE;
		t1 = G->time < (E (f)->vr_flare_end - G->VR_MELEE_GUN_LAND_);
	}
	return t0 && t1;
}

// vr_flaregun.qc:441
void W_FireFlareGun (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireFlareGun);
	float clip, player, barrel, ternary, speed, d, g_, vol, ternary_77522, t0, t1, t3, t4;
	int f, ternary_77521;
	glm::vec3 from, dir, carried, ternary_77517, v3;
	// float clip = VRGetWeaponClip(xHand);
	clip = qc::VRGetWeaponClip (self, xHand);
	// if(clip < 1)
	if (clip < 1.0f)
	{
		// return;
		return;
	}
	// float player = (self.flags & FL_CLIENT) != 0;
	player = (float)((int)self->flags & (int)G->FL_CLIENT_) != 0.0f;
	// float barrel = clip >= VR_FlareGun_Barrels() ? 0 : 1; // (2 left: the top's; 1: the bottom's)
	t0 = clip >= qc::VR_FlareGun_Barrels ();
	if (QI (t0))
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	barrel = ternary;
	// if(player)
	if (player != 0.0f)
	{
		// from = VR_FlareGun_Muzzle(xHand, barrel); // (makevectors: its fire rotation's)
		from = qc::VR_FlareGun_Muzzle (self, xHand, barrel);
		// else
		// makevectors(VRGetWeaponFireRot(xHand));
	}
	else
	{
		bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
		// from = VRGetMuzzlePos(xHand);
		from = (self->muzzlepos * float (xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float (xHand == G->cVR_OffHand));
		// vector dir = v_forward;
	}
	dir = G->v_forward;
	// float speed = max(100, cvar_hget(cvarh_vr_flaregun_speed));
	speed = qbi::max_ (100.0f, qbi::cvar_hget (G->cvarh_vr_flaregun_speed));
	// if(!player && self.enemy)
	if ((!player) && self->enemy.bits ())
	{
		// float d = vlen(self.enemy.origin - from);
		d = qbi::vlen (E (self->enemy)->origin - from);
		// float g = max(0.01, cvar_hget(cvarh_vr_flaregun_gravity)) * cvar_hget(cvarh_sv_gravity);
		t1 = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_flaregun_gravity));
		g_ = t1 * qbi::cvar_hget (G->cvarh_sv_gravity);
		// dir_z = dir_z + min(0.2, g * d / (2 * speed * speed));
		dir.z = dir.z + qbi::min_ (0.200000003f, (g_ * d) / ((2.0f * speed) * speed));
		// dir = normalize(dir);
		dir = qbi::normalize (dir);
	}
	// float vol = max(0, min(4, cvar_hget(cvarh_vr_flaregun_volume)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flaregun_volume);
	vol = qbi::max_ (0.0f, qbi::min_ (4.0f, F (OFS_RETURN)));
	// sound_pitch(self, VRGetGunChannel(xHand), "weapons/grenade.wav", vol, ATTN_NORM, 122 + crandom() * 4);
	t4 = (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand));
	t3 = qc::crandom () * 4.0f;
	qc::sound_pitch (self, t4, qstr::weapons_grenade_wav, vol, G->TRUE_, 122.0f + t3);
	// sound_pitch(self, CHAN_AUTO, "weapons/sgun1.wav", vol * 0.35, ATTN_NORM, 140 + crandom() * 6);
	t3 = vol * 0.349999994f;
	t4 = qc::crandom () * 6.0f;
	qc::sound_pitch (self, G->cVR_OffHand, qstr::weapons_sgun1_wav, t3, G->TRUE_, 140.0f + t4);
	// vector carried = player ? vrProjectileVelocity(xHand, VR_PROJK_LOBBED) : '0 0 0';
	if (player != 0.0f)
	{
		v3 = qc::vrProjectileVelocity (self, xHand, G->TRUE_);
		ternary_77517 = v3;
	}
	else
	{
		ternary_77517 = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	carried = ternary_77517;
	// entity f = VR_Flare_Launch(from, dir, speed, carried);
	f = qc::VR_Flare_Launch (self, from, dir, speed, carried).ofs ();
	// if(player)
	if (player != 0.0f)
	{
		// VRSetWeaponClip(xHand, clip - 1);
		qc::VRSetWeaponClip (self, xHand, clip - 1.0f);
		// updateAmmoCounters();
		qc::updateAmmoCounters (self);
		// VR_ShotLaunched(f, xHand); // behind what the muzzle is inside (VR_ShotPlace)
		qc::VR_ShotLaunched (self, Ent (f), xHand);
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.punchangle_x = -2;
	QSETF (self, fld::punchangle_x, 269963, -2.0f);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp; slot 37's Recoil, Flash)
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.1, 90, 1);
	qc::VRGunHaptic (self, xHand, 0.100000001f, 90.0f, 1.0f);
	// particle2(from, '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 2);
	bi::particle2 (from, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_HIP_HOLSTER_, 2.0f);
	// if(player)
	if (player != 0.0f)
	{
		// if(xHand == cVR_OffHand)
		if (xHand == G->cVR_OffHand)
		{
			// self.vr_fg_smoke2 = time + 0.3;
			self.set (&qfields::vr_fg_smoke2, G->time + 0.300000012f);
			// self.vr_fg_barrel2 = barrel;
			self.set (&qfields::vr_fg_barrel2, barrel);
			// else
			// self.vr_fg_smoke = time + 0.3;
		}
		else
		{
			self.set (&qfields::vr_fg_smoke, G->time + 0.300000012f);
			// self.vr_fg_barrel = barrel;
			self.set (&qfields::vr_fg_barrel, barrel);
			// vr_fg_shots++;
		}
		G->vr_fg_shots = G->vr_fg_shots + 1.0f;
		// vr_fg_lastflare = f;
		G->vr_fg_lastflare = Ent (f);
		// vr_fg_lastfrom = f.origin;
		G->vr_fg_lastfrom = E (f)->origin;
		// vr_fg_lastfwd = VRGetWeaponFireRotFwd(xHand);
		G->vr_fg_lastfwd = qc::VRGetWeaponFireRotFwd (self, xHand);
		// vr_fg_lastbarrel = barrel;
		G->vr_fg_lastbarrel = barrel;
	}
	// if(cvar_hget(cvarh_vr_debug_shots) || cvar_hget(cvarh_developer))
	t3 = qbi::cvar_hget (G->cvarh_vr_debug_shots);
	if (!(t3 != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_developer);
	}
	if (t3 || F (OFS_RETURN))
	{
		// dprint(sprintf("flaregun: hand %g fired its %s barrel from %v at %v, %g left\n", xHand, barrel ? "bottom" : "top",
		if (barrel != 0.0f)
		{
			ternary_77521 = qstr::bottom.id ();
		}
		else
		{
			ternary_77521 = qstr::top.id ();
			// from, f.velocity, player ? VRGetWeaponClip(xHand) : clip - 1));
		}
		if (player != 0.0f)
		{
			t3 = qc::VRGetWeaponClip (self, xHand);
			ternary_77522 = t3;
		}
		else
		{
			ternary_77522 = clip - 1.0f;
		}
		bi::dprint (
		    bi::sprintf (qstr::flaregun_hand_g_fired_its_s, xHand, ternary_77521, from, E (f)->velocity, ternary_77522));
	}
	// };
}

// vr_flaregun.qc:516
void VR_FlareGun_Attack (Ent self, float xHand, float, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlareGun_Attack);
	float rearm, cool, t0, t1, t3;
	// float rearm = VR_IMPL_SELECT(xHand, self.vr_fg_rearm2, self.vr_fg_rearm);
	t0 = self->vr_fg_rearm * (xHand != G->cVR_OffHand);
	rearm = t0 + (self->vr_fg_rearm2 * (xHand == G->cVR_OffHand));
	// if(rearm && !(VR_Haste_FullAuto(self) && VRGetWeaponClip(xHand) >= 1))
	t0 = rearm != 0.0f;
	if (QI (t0))
	{
		t0 = qc::VR_Haste_FullAuto (self);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = qc::VRGetWeaponClip (self, xHand) >= 1.0f;
		}
		t0 = !(t0 && t1);
	}
	if (rearm && t0)
	{
		// return;
		return;
	}
	// if(xHand == cVR_OffHand) { self.vr_fg_rearm2 = TRUE; } else { self.vr_fg_rearm = TRUE; }
	if (xHand == G->cVR_OffHand)
	{
		self.set (&qfields::vr_fg_rearm2, G->TRUE_);
	}
	else
	{
		self.set (&qfields::vr_fg_rearm, G->TRUE_);
		// float cool = max(0.05, cvar_hget(cvarh_vr_flaregun_cooldown));
	}
	cool = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_flaregun_cooldown));
	// if(VRGetWeaponClip(xHand) < 1)
	t0 = qc::VRGetWeaponClip (self, xHand) < 1.0f;
	if (QI (t0))
	{
		// sound(self, VRGetHandChannel(xHand), "gunclick.wav", 1, ATTN_NORM);
		qc::sound (self,
		           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
		               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
		           qstr::gunclick_wav,
		           1.0f,
		           G->TRUE_);
		// VRGunHaptic(xHand, 0.02, 200, 0.3);
		qc::VRGunHaptic (self, xHand, 0.0199999996f, 200.0f, 0.300000012f);
		// *xOutAttackFinished = time + cool;
		QCPP_STOREP (xOutAttackFinished, QI (G->time + cool));
		// vr_fg_dry++;
		G->vr_fg_dry = G->vr_fg_dry + 1.0f;
		qc::VR_OneUse_SpentIn (self, xHand, true); // the one-use weapons' spent tell again (oneusecues)
		// if(cvar_hget(cvarh_vr_debug_shots) || cvar_hget(cvarh_developer))
		t3 = qbi::cvar_hget (G->cvarh_vr_debug_shots);
		if (!(t3 != 0.0f))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_developer);
		}
		if (t3 || F (OFS_RETURN))
		{
			// dprint(sprintf("flaregun: dry click, hand %g (spent)\n", xHand));
			bi::dprint (bi::sprintf (qstr::flaregun_dry_click_hand_g_spent, xHand));
		}
		// return;
		return;
	}
	// self.show_hostile = time + 1;
	self.set (&qfields::show_hostile, G->time + 1.0f);
	// VR_Stealth_Shot(self, WID_FLAREGUN); // QVR: heard by its loudness (vr_stealth.qc)
	qc::VR_Stealth_Shot (self, 30.0f);
	// RuneApplyBlackNoise(self);
	qc::RuneApplyBlackNoise (self);
	// SuperDamageSound();
	qc::SuperDamageSound (self);
	// W_FireFlareGun(xHand);
	qc::W_FireFlareGun (self, xHand);
	// *xOutAttackFinished = time + RuneApplyHell(cool, self);
	F (OFS_RETURN) = qc::RuneApplyHell (cool, self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	if (qc::VRGetWeaponClip (self, xHand) < 1.0f)
	{
		qc::VR_OneUse_SpentIn (self, xHand, false); // both flares out: the one-use weapons' spent tell (oneusecues)
	}
	// };
}

// vr_flaregun.qc:547
void VR_FlareGun_HandFrame (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlareGun_HandFrame);
	float at, b, t8;
	// if(VRGetWeapon(xHand) != WID_FLAREGUN)
	if (((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) != 30.0f)
	{
		// if(xHand == cVR_OffHand) { self.vr_fg_rearm2 = FALSE; self.vr_fg_smoke2 = 0; }
		if (xHand == G->cVR_OffHand)
		{
			self.set (&qfields::vr_fg_rearm2, 0.0f);
			self.set (&qfields::vr_fg_smoke2, 0.0f);
			// return;
			return;
		}
		// else                     { self.vr_fg_rearm = FALSE; self.vr_fg_smoke = 0; }
		self.set (&qfields::vr_fg_rearm, 0.0f);
		self.set (&qfields::vr_fg_smoke, 0.0f);
		// return;
		return;
	}
	// if(!VRGetFireButtonPressed(xHand))
	if (!QI ((self->button0 * (xHand != G->cVR_OffHand)) + (self->button3 * (xHand == G->cVR_OffHand))))
	{
		// if(xHand == cVR_OffHand) { self.vr_fg_rearm2 = FALSE; } else { self.vr_fg_rearm = FALSE; }
		if (xHand == G->cVR_OffHand)
		{
			self.set (&qfields::vr_fg_rearm2, 0.0f);
		}
		else
		{
			self.set (&qfields::vr_fg_rearm, 0.0f);
			// float at = VR_IMPL_SELECT(xHand, self.vr_fg_smoke2, self.vr_fg_smoke);
		}
	}
	t8 = self->vr_fg_smoke * (xHand != G->cVR_OffHand);
	at = t8 + (self->vr_fg_smoke2 * (xHand == G->cVR_OffHand));
	// if(at > 0 && time >= at)
	if ((at > 0.0f) && (G->time >= at))
	{
		// float b = VR_IMPL_SELECT(xHand, self.vr_fg_barrel2, self.vr_fg_barrel);
		t8 = self->vr_fg_barrel * (xHand != G->cVR_OffHand);
		b = t8 + (self->vr_fg_barrel2 * (xHand == G->cVR_OffHand));
		// particle2(VR_FlareGun_Muzzle(xHand, b), '0 0 0', QVR_PARTICLE_PRESET_SMOKE, 3);
		QSETV (OFS_PARM0, qc::VR_FlareGun_Muzzle (self, xHand, b));
		QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 0.0f));
		F (OFS_PARM2) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		F (OFS_PARM3) = 3.0f;
		QCPP_BUILTIN (270182, 4, 67); // particle2
		// if(xHand == cVR_OffHand) { self.vr_fg_smoke2 = 0; } else { self.vr_fg_smoke = 0; }
		if (xHand == G->cVR_OffHand)
		{
			self.set (&qfields::vr_fg_smoke2, 0.0f);
			// };
			return;
		}
		// if(xHand == cVR_OffHand) { self.vr_fg_smoke2 = 0; } else { self.vr_fg_smoke = 0; }
		self.set (&qfields::vr_fg_smoke, 0.0f);
	}
	// };
}

// vr_flaregun.qc:570
void VR_FlareGun_PlayerFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlareGun_PlayerFrame);
	// VR_FlareGun_HandFrame(cVR_MainHand);
	qc::VR_FlareGun_HandFrame (self, G->TRUE_);
	// VR_FlareGun_HandFrame(cVR_OffHand);
	qc::VR_FlareGun_HandFrame (self, G->cVR_OffHand);
	// };
}

// vr_flaregun.qc:579
Ent VR_FlareGun_Spawn (Ent xFrom, glm::vec3 xOrg, glm::vec3 xAngles, glm::vec3 xVel, float xClip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlareGun_Spawn);
	float t0;
	glm::vec3 ternary;
	// if(xAngles == '0 0 0')
	if (qveq (xAngles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// xAngles = randomVec(180);
		xAngles = qc::randomVec (180.0f);
	}
	// return CreateThrownWeapon(xFrom, WID_FLAREGUN, 0 /* weaponflags ./, WeaponInst_New(xClip),
	// xVel, xVel == '0 0 0' ? '0 0 0' : randomVec(60),
	t0 = qc::WeaponInst_New (xClip).bits ();
	if (qveq (xVel, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary = qc::randomVec (60.0f);
		// WeaponIdToThrowDamage(WID_FLAREGUN));
	}
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (30.0f);
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = F (OFS_RETURN);
	return Ent (QCALLI (qc::CreateThrownWeapon, xFrom, 30.0f, 0.0f, t0, xOrg, xAngles, xVel, ternary));
}

// vr_flaregun.qc:597
void VR_FlareGun_OnCrate (Ent xCrate, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlareGun_OnCrate);
	float t0;
	int g_;
	// if(!(cratecrowbar(i) & CRATETOP_FLAREGUN))
	bi::cratecrowbar (i);
	if (!QI ((float)((int)F (OFS_RETURN) & (int)G->VR_ATT_DAGGER_)))
	{
		// return;
		return;
	}
	// entity g = VR_FlareGun_Spawn(xCrate, xCrate.origin, '0 0 90', '0 0 0', VR_FlareGun_Barrels());
	F (OFS_RETURN) = qc::VR_FlareGun_Barrels ();
	g_ = qc::VR_FlareGun_Spawn (xCrate, E (xCrate)->origin, glm::vec3 (0.0f, 0.0f, 90.0f), glm::vec3 (0.0f, 0.0f, 0.0f), F (OFS_RETURN))
	         .ofs ();
	// if(!g || !cratecrowbarput(g, i, CRATETOP_FLAREGUN))
	if (QCPP_ENOT (g_) || !bi::cratecrowbarput (Ent (g_), i, G->VR_ATT_DAGGER_))
	{
		// if(g) { remove(g); }
		if (g_)
		{
			bi::remove (Ent (g_));
		}
		// return;
		return;
	}
	// if(cvar_hget(cvarh_developer))
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("flaregun: one on crate %g at %v\n", i, g.origin));
		bi::dprint (bi::sprintf (qstr::flaregun_one_on_crate_g_at, i, E (g_)->origin));
	}
	// };
}

/*QUAKED weapon_flaregun (0 .5 .8) (-16 -16 0) (16 16 32)
Quake VR's flare gun: disposable, double-barrelled, two flares (no ammo of its own: spent, throw it away). Its flares set
what they hit on fire, stick burning red in walls, or drift down lighting a wide area fired into the air. It lies where
it is placed (it falls and settles); "angle" or "angles": how it lies (none: any way).
*/
// vr_flaregun.qc:620
void weapon_flaregun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_flaregun);
	// VR_FlareGun_Spawn(self, self.origin, self.angles, '0 0 0', VR_FlareGun_Barrels());
	QCPP_CALL (270263, 0, qct::VR_FlareGun_Barrels);
	QSETV (OFS_PARM1, self->origin);
	QSETV (OFS_PARM2, self->angles);
	I (OFS_PARM0) = self.ofs ();
	QSETV (OFS_PARM3, glm::vec3 (0.0f, 0.0f, 0.0f));
	F (OFS_PARM4) = F (OFS_RETURN);
	QCPP_CALL (270269, 5, qct::VR_FlareGun_Spawn);
	// remove(self);
	bi::remove (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FlareGun_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlareGun_Precache ();
	QCPP_DONEG ();
}
void VR_FlareGun_Barrels ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlareGun_Barrels ();
}
void VR_FlareGun_Skin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlareGun_Skin (F (OFS_PARM0));
}
void VR_FlareGun_Counter ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlareGun_Counter (game::self (), F (OFS_PARM0));
}
void VR_FlareGun_Muzzle ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FlareGun_Muzzle (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Flare_Log ()
{
	float* const qg = qcvm->globals;
	qc::VR_Flare_Log (Ent (I (OFS_PARM0)), game::Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Flare_Out ()
{
	float* const qg = qcvm->globals;
	qc::VR_Flare_Out (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Flare_Hiss ()
{
	float* const qg = qcvm->globals;
	qc::VR_Flare_Hiss (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Flare_Stick ()
{
	float* const qg = qcvm->globals;
	qc::VR_Flare_Stick (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Flare_Drop ()
{
	float* const qg = qcvm->globals;
	qc::VR_Flare_Drop (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Flare_Ignite ()
{
	float* const qg = qcvm->globals;
	qc::VR_Flare_Ignite (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Flare_Strike ()
{
	float* const qg = qcvm->globals;
	qc::VR_Flare_Strike (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Flare_Touch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Flare_Touch ();
	QCPP_DONEG ();
}
void VR_Flare_Drift ()
{
	float* const qg = qcvm->globals;
	qc::VR_Flare_Drift (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Flare_RagdollHit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Flare_RagdollHit (Ent (I (OFS_PARM0)));
}
void VR_Flare_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_Flare_Think ();
	QCPP_DONEG ();
}
void VR_Flare_Launch ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Flare_Launch (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), QV (OFS_PARM3)).ofs ();
}
void VR_Flare_Lit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Flare_Lit (Ent (I (OFS_PARM0)));
}
void W_FireFlareGun ()
{
	float* const qg = qcvm->globals;
	qc::W_FireFlareGun (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlareGun_Attack ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlareGun_Attack (game::self (), F (OFS_PARM0), F (OFS_PARM1), I (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_FlareGun_HandFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlareGun_HandFrame (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlareGun_PlayerFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlareGun_PlayerFrame (game::self ());
	QCPP_DONEG ();
}
void VR_FlareGun_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FlareGun_Spawn (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4))
	                     .ofs ();
}
void VR_FlareGun_OnCrate ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlareGun_OnCrate (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void weapon_flaregun ()
{
	float* const qg = qcvm->globals;
	qc::weapon_flaregun (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
