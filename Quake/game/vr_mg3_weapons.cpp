// vr_mg3_weapons.cpp -- the game code of QuakeC's vr_mg3_weapons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_weapons.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_MG3_Weapons_Precache = 3633;
constexpr int MG3_SuperAxe_Glow = 3634;
constexpr int MG3_SuperAxe_EndChain = 3635;
constexpr int MG3_SuperAxe_Strike = 3636;
constexpr int W_SuperAxeMelee = 3637;
constexpr int MG3_SuperAxe_PlayerFrame = 3638;
constexpr int MG3_SuperAxe_Touch = 3639;
constexpr int weapon_superaxe = 3640;
constexpr int MG3_SuperAxe_SpawnAhead = 3641;
constexpr int VR_MG3_Weapons_Frame = 3642;
constexpr int VR_IsMeleeBlow = 3643;
constexpr int MG3_AxeButton_Struck = 3644;
constexpr int MG3_AxeButton_Touch = 3645;
constexpr int func_axe_button = 3646;
constexpr int MG3_LaserScale = 3647;
constexpr int MG3_BloodyShotgunRefire = 3648;
constexpr int MG3_Bloody_Touch = 3649;
constexpr int MG3_Bloody_Check = 3650;
constexpr int MG3_Bloody_Spawn = 3651;
constexpr int MG3_Bloody_Prop = 3652;
constexpr int toolgun_bloody_sg = 3653;
constexpr int toolgun_bloody_ssg = 3654;
constexpr int MG3_Bloody_PropTaken = 3655;
constexpr int weapon_bloody_sg = 3656;
constexpr int weapon_bloody_ssg = 3657;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bloody_s_prop_taken_bloody_bits {58196}; // "bloody: %s prop taken, bloody bits %g, shells %g\n"
constexpr game::StrImm bloody_s_removed_not_a_bloody {58192}; // "bloody: %s removed (not a Bloody Nightmare new game)\n"
constexpr game::StrImm bloody_s_taken_bloody_bits_g {58191}; // "bloody: %s taken, bloody bits %g, shells %g\n"
constexpr game::StrImm bloody_shotgun {58194}; // "Bloody Shotgun"
constexpr game::StrImm bloody_super_shotgun {58195}; // "Bloody Super Shotgun"
constexpr game::StrImm first {58185}; // "first"
constexpr game::StrImm func_weapon_grabbable {58193}; // "func_weapon_grabbable"
constexpr game::StrImm hipweap_mjolhit_wav {56968}; // "hipweap/mjolhit.wav"
constexpr game::StrImm hipweap_mjolslap_wav {56967}; // "hipweap/mjolslap.wav"
constexpr game::StrImm hipweap_mjoltink_wav {56969}; // "hipweap/mjoltink.wav"
constexpr game::StrImm mg3_map2_secret_weapon {58190}; // "$mg3_map2_secret_weapon"
constexpr game::StrImm mg3_qc_axe_button {58188}; // "$mg3_qc_axe_button"
constexpr game::StrImm monster_szombie {56479}; // "monster_szombie"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm owned_mg3_progs_g_hammer_mdl {58181}; // "owned/mg3/progs/g_hammer.mdl"
constexpr game::StrImm owned_mg3_progs_v_hammer_glow {53465}; // "owned/mg3/progs/v_hammer_glow.mdl"
constexpr game::StrImm owned_mg3_progs_v_hammer_mdl {53464}; // "owned/mg3/progs/v_hammer.mdl"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_g_shot0_mdl {53940}; // "progs/g_shot0.mdl"
constexpr game::StrImm progs_g_shot_mdl {53941}; // "progs/g_shot.mdl"
constexpr game::StrImm second {58184}; // "second"
constexpr game::StrImm struck {58187}; // "struck"
constexpr game::StrImm superaxe_burst_on_s_hand_g {58182}; // "superaxe: burst on %s (hand %g), %g cells left\n"
constexpr game::StrImm superaxe_pickup_teleported_its_taker_g {58186}; // "superaxe: pickup teleported its taker %g units\n"
constexpr game::StrImm superaxe_s_blow_on_s_1f {58183}; // "superaxe: %s blow on %s: %.1f (hand %g)\n"
constexpr game::StrImm weapon_shotgun {54093}; // "weapon_shotgun"
constexpr game::StrImm weapon_superaxe {54136}; // "weapon_superaxe"
constexpr game::StrImm weapon_supershotgun {54096}; // "weapon_supershotgun"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg3_weapons.qc:47
void VR_MG3_Weapons_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MG3_Weapons_Precache);
	float t0;
	// if(!VR_Pack_WeaponAvailable(WID_SUPERAXE))
	t0 = qc::VR_Pack_WeaponAvailable (18.0f);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// precache_model("owned/mg3/progs/v_hammer.mdl");
	bi::precache_model (qstr::owned_mg3_progs_v_hammer_mdl);
	// precache_model("owned/mg3/progs/v_hammer_glow.mdl");
	bi::precache_model (qstr::owned_mg3_progs_v_hammer_glow);
	// if(fileexists("owned/mg3/progs/g_hammer.mdl"))
	t0 = bi::fileexists (qstr::owned_mg3_progs_g_hammer_mdl) != 0.0f;
	if (QI (t0))
	{
		// precache_model("owned/mg3/progs/g_hammer.mdl"); // (the classic pickup: weapon_superaxe)
		bi::precache_model (qstr::owned_mg3_progs_g_hammer_mdl);
	}
	// precache_sound("hipweap/mjolslap.wav");
	bi::precache_sound (qstr::hipweap_mjolslap_wav);
	// precache_sound("hipweap/mjoltink.wav");
	bi::precache_sound (qstr::hipweap_mjoltink_wav);
	// precache_sound("hipweap/mjolhit.wav");
	bi::precache_sound (qstr::hipweap_mjolhit_wav);
	// };
}

// vr_mg3_weapons.qc:65
void MG3_SuperAxe_Glow (Ent p, float xHand, float xGlow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperAxe_Glow);
	int m, ternary;
	// string m = xGlow ? "owned/mg3/progs/v_hammer_glow.mdl" : "owned/mg3/progs/v_hammer.mdl";
	if (xGlow != 0.0f)
	{
		ternary = qstr::owned_mg3_progs_v_hammer_glow.id ();
	}
	else
	{
		ternary = qstr::owned_mg3_progs_v_hammer_mdl.id ();
	}
	m = ternary;
	// if(xHand == cVR_MainHand && p.weapon == WID_SUPERAXE)
	if (xHand == G->TRUE_ && E (p)->weapon == 18.0f)
	{
		// p.weaponmodel = m;
		p.set (&qfields::weaponmodel, game::Str (m));
		// };
		return;
	}
	// else if(xHand == cVR_OffHand && p.weapon2 == WID_SUPERAXE)
	if (xHand == G->cVR_OffHand && E (p)->weapon2 == 18.0f)
	{
		// p.weaponmodel2 = m;
		p.set (&qfields::weaponmodel2, game::Str (m));
	}
	// };
}

// vr_mg3_weapons.qc:78
void MG3_SuperAxe_EndChain (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperAxe_EndChain);
	// if(p.vr_superaxe_until)
	if (E (p)->vr_superaxe_until != 0.0f)
	{
		// MG3_SuperAxe_Glow(p, p.vr_superaxe_hand, FALSE);
		qc::MG3_SuperAxe_Glow (p, E (p)->vr_superaxe_hand, G->cVR_OffHand);
	}
	// p.vr_superaxe_until = 0;
	p.set (&qfields::vr_superaxe_until, 0.0f);
	// p.vr_superaxe_mark = world;
	p.set (&qfields::vr_superaxe_mark, G->world);
	// };
}

// vr_mg3_weapons.qc:90
float MG3_SuperAxe_Strike (float xHand, Ent xVictim, glm::vec3 xAt, float xDmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperAxe_Strike);
	float second;
	int t1 = I (83218); // (read before written on a path: the VM's slot)
	int ternary, t0;
	// if(xVictim.classname == "monster_zombie" || xVictim.classname == "monster_szombie")
	t0 = QI (QCPP_SEQ (E (xVictim)->classname, qstr::monster_zombie));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (xVictim)->classname, qstr::monster_szombie));
	}
	if (QF (t0) || QF (t1))
	{
		// xDmg *= 3; // MG3: 120 for 40
		xDmg = xDmg * 3.0f;
		// else if(xVictim.health - xDmg < 0)
	}
	else if ((E (xVictim)->health - xDmg) < 0.0f)
	{
		// xDmg *= 2; // make sure to gib on an axe kill
		xDmg = xDmg * 2.0f;
	}
	// float second = self.vr_superaxe_until > time;
	second = E (G->self)->vr_superaxe_until > G->time;
	// if(second && self.vr_superaxe_mark == xVictim && self.waterlevel < 2 && self.ammo_cells >= MG3_SUPERAXE_BURST_CELLS)
	t0 = QI (second != 0.0f);
	if (t0)
	{
		t0 = QI (E (G->self)->vr_superaxe_mark == xVictim);
	}
	t0 = QI (second && QF (t0));
	if (t0)
	{
		t1 = QI (E (G->self)->waterlevel < 2.0f);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (G->self)->ammo_cells >= G->VR_GRAB_AMMO_POUCH_);
	}
	if (QF (t0) && QF (t1))
	{
		// MG3_SuperAxe_EndChain(self);
		qc::MG3_SuperAxe_EndChain (G->self);
		// delAmmoOrClipAndUpdateCounter(xHand, AID_CELLS, MG3_SUPERAXE_BURST_CELLS);
		qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->VR_GRAB_AMMO_POUCH_);
		// trace_endpos = xAt;
		G->trace_endpos = xAt;
		// HIP_SpawnMjolnirBase(xHand);
		qc::HIP_SpawnMjolnirBase (game::self (), xHand);
		// vr_superaxe_bursts++;
		G->vr_superaxe_bursts = G->vr_superaxe_bursts + 1.0f;
		// if(cvar_hget(cvarh_developer))
		t0 = QI (qbi::cvar_hget (G->cvarh_developer) != 0.0f);
		if (t0)
		{
			// dprint(sprintf("superaxe: burst on %s (hand %g), %g cells left\n", xVictim.classname, xHand, self.ammo_cells));
			bi::dprint (
			    bi::sprintf (qstr::superaxe_burst_on_s_hand_g, E (xVictim)->classname.bits (), xHand, E (G->self)->ammo_cells));
		}
		// return TRUE;
		return G->TRUE_;
	}
	// if(second)
	if (second != 0.0f)
	{
		// MG3_SuperAxe_EndChain(self); // a second blow: on another, or with no cells, or under water: only its damage
		qc::MG3_SuperAxe_EndChain (G->self);
		// else
		// self.vr_superaxe_mark = xVictim;
	}
	else
	{
		game::self ().set (&qfields::vr_superaxe_mark, xVictim);
		// self.vr_superaxe_until = time + max(0.05, cvar_hget(cvarh_vr_superaxe_burst_window));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_superaxe_burst_window);
		F (OFS_RETURN) = qbi::max_ (0.0500000007f, F (OFS_RETURN));
		game::self ().set (&qfields::vr_superaxe_until, G->time + F (OFS_RETURN));
		// self.vr_superaxe_hand = xHand;
		game::self ().set (&qfields::vr_superaxe_hand, xHand);
		// if(self.ammo_cells >= MG3_SUPERAXE_BURST_CELLS)
		if (E (G->self)->ammo_cells >= G->VR_GRAB_AMMO_POUCH_)
		{
			// MG3_SuperAxe_Glow(self, xHand, TRUE);
			qc::MG3_SuperAxe_Glow (G->self, xHand, G->TRUE_);
		}
		// xVictim.axhitme = 1;
	}
	xVictim.set (&qfields::axhitme, 1.0f);
	// VR_DamageCredit_SetWeapon(self, WID_SUPERAXE);
	qc::VR_DamageCredit_SetWeapon (G->self, 18.0f);
	// VR_HitBlood(xVictim, xAt, v_forward, xDmg);
	qc::VR_HitBlood (xVictim, xAt, G->v_forward, xDmg);
	// T_Damage_VRMelee(xVictim, self, self, xDmg);
	qc::T_Damage_VRMelee (xVictim, G->self, G->self, xDmg);
	// if(cvar_hget(cvarh_developer))
	t0 = QI (qbi::cvar_hget (G->cvarh_developer) != 0.0f);
	if (t0)
	{
		// dprint(sprintf("superaxe: %s blow on %s: %.1f (hand %g)\n", second ? "second" : "first", xVictim.classname, xDmg, xHand));
		if (second != 0.0f)
		{
			ternary = qstr::second.id ();
		}
		else
		{
			ternary = qstr::first.id ();
		}
		bi::dprint (bi::sprintf (qstr::superaxe_s_blow_on_s_1f, ternary, E (xVictim)->classname.bits (), xDmg, xHand));
	}
	// return FALSE;
	return 0.0f;
}

// vr_mg3_weapons.qc:145
void W_SuperAxeMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_SuperAxeMelee);
	float xdmg, t0, t7;
	int victim;
	glm::vec3 org;
	// float xdmg = VRMeleeDmg(xHand, cvar_hget(cvarh_vr_dmg_superaxe));
	xdmg = qc::VRMeleeDmg (game::self (), xHand, qbi::cvar_hget (G->cvarh_vr_dmg_superaxe));
	// if(!VRDoMeleeAttackTracelineFor(xHand, 22, 12))
	t0 = qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 12.0f);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// vector org = trace_endpos - v_forward * 4;
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// if(trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// entity victim = trace_ent; // (T_Damage may trace: an explosive box blowing up)
		victim = G->trace_ent.ofs ();
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand (game::self (), xHand);
		// MG3_SuperAxe_Strike(xHand, victim, org, xdmg);
		qc::MG3_SuperAxe_Strike (xHand, Ent (victim), org, xdmg);
		// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
		if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
		{
			// VR_SoundVaried(self, VRGetGunChannel(xHand), VR_Melee_HitSoundOn(victim, "hipweap/mjolslap.wav", TRUE), 1, ATTN_NORM);
			t7 = (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand));
			I (OFS_RETURN) = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::hipweap_mjolslap_wav, G->TRUE_).id ();
			qc::VR_SoundVaried (G->self, t7, game::Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
			// VRSetMeleeHitSoundPlayed(xHand, TRUE);
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
		}
		// return;
		return;
	}
	// MG3_SuperAxe_EndChain(self); // a wall or the air: the chain ends (MG3: last_mjolnir_hit = world)
	qc::MG3_SuperAxe_EndChain (G->self);
	// VR_Melee_WallMark(xHand, xdmg, FALSE); // its head's chop (vr_decal_melee)
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, G->cVR_OffHand);
	// if(trace_fraction != 1.0 && VRGetMeleeHitSoundPlayed(xHand) == FALSE)
	if (G->trace_fraction != 1.0f &&
	    ((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
	{
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand (game::self (), xHand);
		// sound(self, VRGetGunChannel(xHand), "hipweap/mjoltink.wav", 1, ATTN_NORM);
		qc::sound (G->self,
		           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
		           qstr::hipweap_mjoltink_wav,
		           1.0f,
		           G->TRUE_);
		// BroadcastGunshotEffect(org);
		qc::BroadcastGunshotEffect (org);
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
	}
	// };
}

// vr_mg3_weapons.qc:181
void MG3_SuperAxe_PlayerFrame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperAxe_PlayerFrame);
	float t2 = F (77504); // (read before written on a path: the VM's slot)
	float h, t0, t1;
	int oldself;
	// if(p.vr_superaxe_until && (time >= p.vr_superaxe_until || VRGetEntWeapon(p, p.vr_superaxe_hand) != WID_SUPERAXE ||
	t0 = E (p)->vr_superaxe_until;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = G->time >= E (p)->vr_superaxe_until;
		if (!QI (t1))
		{
			t2 = E (p)->vr_superaxe_hand;
			t2 = ((E (p)->weapon * (t2 != G->cVR_OffHand)) + (E (p)->weapon2 * (t2 == G->cVR_OffHand))) != 18.0f;
		}
		t1 = t1 || t2;
		if (!QI (t1))
		{
			// p.ammo_cells < MG3_SUPERAXE_BURST_CELLS))
			t2 = E (p)->ammo_cells < G->VR_GRAB_AMMO_POUCH_;
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// if(time >= p.vr_superaxe_until || VRGetEntWeapon(p, p.vr_superaxe_hand) != WID_SUPERAXE)
		t0 = G->time >= E (p)->vr_superaxe_until;
		if (!QI (t0))
		{
			t1 = E (p)->vr_superaxe_hand;
			t1 = ((E (p)->weapon * (t1 != G->cVR_OffHand)) + (E (p)->weapon2 * (t1 == G->cVR_OffHand))) != 18.0f;
		}
		if (t0 || t1)
		{
			// MG3_SuperAxe_EndChain(p);
			qc::MG3_SuperAxe_EndChain (p);
			// else
			// MG3_SuperAxe_Glow(p, p.vr_superaxe_hand, FALSE); // spent below 15: no glow, the chain goes on (no burst)
		}
		else
		{
			qc::MG3_SuperAxe_Glow (p, E (p)->vr_superaxe_hand, G->cVR_OffHand);
			// if(!VR_Pack_WeaponAvailable(WID_SUPERAXE))
		}
	}
	t0 = qc::VR_Pack_WeaponAvailable (18.0f);
	if (!QI (t0))
	{
		// entity oldself = self;
		oldself = G->self.ofs ();
		// self = p;
		G->self = p;
		// for(float h = cVR_MainHand; h <= cVR_OffHand; h++)
		h = G->TRUE_;
		for (;;)
		{
			frame.loop ();
			if (!(h <= G->cVR_OffHand))
				break;
			// if(VRGetEntWeapon(p, h) == WID_SUPERAXE)
			if (((E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand))) == 18.0f)
			{
				// VR_WeaponUtil_EntAddWeapon(p, WID_AXE);
				qc::VR_WeaponUtil_EntAddWeapon (p, 2.0f);
				// VRGiveEntWeapon(p, h, WID_AXE, 0, 0);
				qc::VRGiveEntWeapon (p, h, 2.0f, 0.0f, 0.0f);
				// W_SetCurrentAmmoFor(h);
				qc::W_SetCurrentAmmoFor (game::self (), h);
			}
			// }
			h = h + 1.0f;
		}
		// self = oldself;
		G->self = Ent (oldself);
	}
	// };
}

// vr_mg3_weapons.qc:215
void MG3_SuperAxe_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperAxe_Touch);
	int t3 = I (83248); // (read before written on a path: the VM's slot)
	int taker, t2;
	glm::vec3 from, org;
	// entity taker = other;
	taker = G->other.ofs ();
	// weapon_touch();
	qc::weapon_touch ();
	// if(self.model != string_null || taker.classname != "player")
	t2 = QI (QCPP_SNE (E (G->self)->model, G->string_null));
	if (!t2)
	{
		t3 = QI (QCPP_SNE (E (taker)->classname, qstr::player));
	}
	if (QF (t2) || QF (t3))
	{
		// return; // not taken
		return;
	}
	// if(self.spawnflags & 128)
	if ((float)((int)E (G->self)->spawnflags & (int)128.0f) != 0.0f)
	{
		// vector from = taker.origin;
		from = E (taker)->origin;
		// vector org = taker.origin;
		org = E (taker)->origin;
		// org_z = taker.origin_z + self.height;
		org.z = E (taker)->origin.z + E (G->self)->height;
		// if(self.height < 0)
		if (E (G->self)->height < 0.0f)
		{
			// org_z += 1;
			org.z = org.z + 1.0f;
		}
		// spawn_tdeath(org, taker);
		qc::spawn_tdeath (org, Ent (taker));
		// setorigin(taker, org);
		bi::setorigin (Ent (taker), org);
		// VR_Carry_Teleported(taker, from); // what the hands carry comes along (vr_carry.qc)
		qc::VR_Carry_Teleported (Ent (taker), from);
		// dprint(sprintf("superaxe: pickup teleported its taker %g units\n", org_z - from_z));
		bi::dprint (bi::sprintf (qstr::superaxe_pickup_teleported_its_taker_g, org.z - from.z));
	}
	// };
}

/*QUAKED weapon_superaxe (0 .5 .8) (-16 -16 0) (16 16 32) X X X X X X X SILENT_TELEPORT
Dawn of the Machine's Super Axe (Quake VR; needs the owned Dawn of the Machine data, else nothing spawns): a great axe,
twice the axe's blow; a second blow on the same monster within Super Axe Burst Window fires a lightning burst (15 cells).
SILENT_TELEPORT (128): taking it drops the taker straight down by "height" (-2048 when unset), as MG3's map2.
"target": fired when it is taken.
*/
// vr_mg3_weapons.qc:245
void weapon_superaxe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_superaxe);
	float t1;
	int t0;
	// self.classname = "weapon_superaxe"; // (an MG3 map's weapon_mjolnir too: weapon_touch knows it by its class)
	self.set (&qfields::classname, qstr::weapon_superaxe);
	// if(self.spawnflags & 128 && !self.height)
	t0 = QI ((float)((int)self->spawnflags & (int)128.0f));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = !self->height;
	}
	if (QF (t0) && t1)
	{
		// self.height = -2048;
		self.set (&qfields::height, -2048.0f);
	}
	// impl_weapon_item("owned/mg3/progs/g_hammer.mdl", WID_SUPERAXE);
	qc::impl_weapon_item (self, qstr::owned_mg3_progs_g_hammer_mdl, 18.0f);
	// if(self.handtouch == weapon_touch)
	if (self->handtouch == G->weapon_touch)
	{
		// self.handtouch = MG3_SuperAxe_Touch;
		self.set (&qfields::handtouch, G->MG3_SuperAxe_Touch);
	}
	// };
}

// vr_mg3_weapons.qc:260
void MG3_SuperAxe_SpawnAhead (Ent p, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperAxe_SpawnAhead);
	int e;
	glm::vec3 fwd, v0, v1;
	// makevectors(p.v_angle);
	bi::makevectors (E (p)->v_angle);
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// fwd_z = 0;
	fwd.z = 0.0f;
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// entity oldself = self;
	// self = e;
	const SelfScope selfScope {Ent (e)};
	// setorigin(e, p.origin + normalize(fwd) * xDist);
	v0 = E (p)->origin;
	v1 = qbi::normalize (fwd) * xDist;
	bi::setorigin (Ent (e), v0 + v1);
	// weapon_superaxe();
	qc::weapon_superaxe (game::self ());
	// self = oldself;
	// };
}

// vr_mg3_weapons.qc:273
void VR_MG3_Weapons_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MG3_Weapons_Frame);
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// MG3_SuperAxe_PlayerFrame(p);
		qc::MG3_SuperAxe_PlayerFrame (Ent (p));
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// };
}

// vr_mg3_weapons.qc:293
float VR_IsMeleeBlow (Ent xInflictor, Ent xAttacker, float xIsVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_IsMeleeBlow);
	float t0, t1;
	// if(xIsVRMelee || hit_kind == QVR_HITKIND_MELEE || hit_kind == QVR_HITKIND_HEADBUTT ||
	t0 = (xIsVRMelee || (G->hit_kind == G->TRUE_)) || (G->hit_kind == G->VR_ATT_DAGGER_);
	// hit_kind == QVR_HITKIND_BASH || hit_kind == QVR_HITKIND_SHOVE)
	t0 = t0 || (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	if (t0 || (G->hit_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(hit_kind == QVR_HITKIND_SHOT || hit_kind == QVR_HITKIND_SPLASH || hit_kind == QVR_HITKIND_BLEED)
	t0 = (G->hit_kind == G->AID_LAVA_NAILS_) || (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	if (t0 || (G->hit_kind == G->AID_PLASMA_))
	{
		// return FALSE;
		return 0.0f;
	}
	// return xInflictor != xAttacker && xInflictor != world && !xInflictor.vr_grenade && VR_Button_Thrown(xInflictor);
	t1 = xInflictor != G->world;
	t0 = ((xInflictor != xAttacker) && t1) && !E (xInflictor)->vr_grenade;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Button_Thrown (xInflictor);
	}
	return t0 && F (OFS_RETURN);
}

// vr_mg3_weapons.qc:308
float MG3_AxeButton_Struck (Ent targ, Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_AxeButton_Struck);
	float t0;
	int t1 = I (83248); // (read before written on a path: the VM's slot)
	// if(VR_IsMeleeBlow(inflictor, attacker, isVRMelee))
	t0 = qc::VR_IsMeleeBlow (inflictor, attacker, isVRMelee) != 0.0f;
	if (QI (t0))
	{
		// vr_button_how = "struck";
		G->vr_button_how = qstr::struck;
		// return TRUE;
		return G->TRUE_;
	}
	// if(!(targ.spawnflags & 1) && attacker.classname == "player" && time >= targ.vr_axebtn_msg)
	t0 = !(float)((int)E (targ)->spawnflags & (int)1.0f);
	if (QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (attacker)->classname, qstr::player));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (G->time >= E (targ)->vr_axebtn_msg);
	}
	if (t0 && QF (t1))
	{
		// targ.vr_axebtn_msg = time + 0.5;
		targ.set (&qfields::vr_axebtn_msg, G->time + 0.5f);
		// centerprint(attacker, "$mg3_qc_axe_button");
		qc::centerprint (attacker, qstr::mg3_qc_axe_button);
	}
	// return FALSE;
	return 0.0f;
}

// vr_mg3_weapons.qc:324
void MG3_AxeButton_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_AxeButton_Touch);
	// if(other.classname == "player")
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// return;
		return;
	}
	// button_touch_any();
	qc::button_touch_any ();
	// };
}

/*QUAKED func_axe_button (0 .5 .8) ? NOMESSAGE
Dawn of the Machine's axe button: a func_button that only a melee blow opens (Quake VR: any blow: an axe, the Super
Axe, a fist, a sword, a gun's butt, a headbutt or bash, a weapon or prop thrown at it); a shot or a blast makes it say
"Use the axe" (NOMESSAGE: nothing). Keys as func_button's: "target", "angle", "wait", "lip", "speed", "sounds".
*/
// vr_mg3_weapons.qc:338
void func_axe_button (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_axe_button);
	// self.health = 1;
	self.set (&qfields::health, 1.0f);
	// func_button();
	qc::func_button (self);
	// if(self.th_die == button_killed)
	if (self->th_die == G->button_killed)
	{
		// self.touch = MG3_AxeButton_Touch;
		self.set (&qfields::touch, G->MG3_AxeButton_Touch);
	}
	// };
}

// vr_mg3_weapons.qc:358
float MG3_LaserScale (float xLit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_LaserScale);
	float ternary, t0;
	// if(!MG3_Campaign())
	t0 = qc::MG3_Campaign ();
	if (!QI (t0))
	{
		// return 1;
		return 1.0f;
	}
	// return xLit ? 20 / 25 : 15 / 18;
	if (xLit != 0.0f)
	{
		ternary = 0.800000012f;
		return ternary;
	}
	ternary = 0.833333313f;
	return ternary;
}

// vr_mg3_weapons.qc:383
float MG3_BloodyShotgunRefire (float xNormal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BloodyShotgunRefire);
	// if(MG3_BloodyBits() & MG3_BLOODY_SG)
	F (OFS_RETURN) = qc::MG3_BloodyBits ();
	if ((float)((int)F (OFS_RETURN) & (int)G->TRUE_) != 0.0f)
	{
		// return xNormal * 0.28 / 0.5;
		return (xNormal * 0.280000001f) / 0.5f;
	}
	// return xNormal;
	return xNormal;
}

// vr_mg3_weapons.qc:393
void MG3_Bloody_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Bloody_Touch);
	int t1 = I (83248); // (read before written on a path: the VM's slot)
	int taker, oldother, t0;
	// entity taker = other;
	taker = G->other.ofs ();
	// weapon_touch();
	qc::weapon_touch ();
	// if(self.model != string_null || taker.classname != "player")
	t0 = QI (QCPP_SNE (E (G->self)->model, G->string_null));
	if (!t0)
	{
		t1 = QI (QCPP_SNE (E (taker)->classname, qstr::player));
	}
	if (QF (t0) || QF (t1))
	{
		// return; // not taken
		return;
	}
	// MG3_SetBloodyBits(MG3_BloodyBits() | self.vr_bloody_bit);
	F (OFS_RETURN) = qc::MG3_BloodyBits ();
	qc::MG3_SetBloodyBits ((float)((int)F (OFS_RETURN) | (int)E (G->self)->vr_bloody_bit));
	// taker.ammo_shells = taker.ammo_shells + max(0, 30 - WeaponIdToInitialAmmoCount(self.weapon));
	t0 = QI (E (taker)->ammo_shells);
	t1 = QI (30.0f - qc::WeaponIdToInitialAmmoCount (E (G->self)->weapon));
	t0 = QI (QF (t0) + qbi::max_ (0.0f, QF (t1)));
	Ent (taker).set (&qfields::ammo_shells, QF (t0));
	// entity oldother = other;
	oldother = G->other.ofs ();
	// other = taker;
	G->other = Ent (taker);
	// bound_other_ammo();
	qc::bound_other_ammo ();
	// other = oldother;
	G->other = Ent (oldother);
	// sprint(taker, "$mg3_map2_secret_weapon");
	qc::sprint (Ent (taker), qstr::mg3_map2_secret_weapon);
	// sprint(taker, "\n"); // (the string has none)
	qc::sprint (Ent (taker), qstr::nl);
	// dprint(sprintf("bloody: %s taken, bloody bits %g, shells %g\n", self.netname, MG3_BloodyBits(), taker.ammo_shells));
	F (OFS_RETURN) = qc::MG3_BloodyBits ();
	bi::dprint (
	    bi::sprintf (qstr::bloody_s_taken_bloody_bits_g, E (G->self)->netname.bits (), F (OFS_RETURN), E (taker)->ammo_shells));
	// };
}

// vr_mg3_weapons.qc:415
void MG3_Bloody_Check (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Bloody_Check);
	float t0;
	int t1 = I (83248); // (read before written on a path: the VM's slot)
	int item;
	// entity item = self.owner;
	item = self->owner.ofs ();
	// if(!(serverflags & MG3_SF_BN_NEWGAME) && item.model != string_null && item.vr_bloody_bit)
	t0 = !(float)((int)G->serverflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (item)->model, G->string_null));
	}
	t0 = t0 && QF (t1);
	if (t0 && E (item)->vr_bloody_bit)
	{
		// dprint(sprintf("bloody: %s removed (not a Bloody Nightmare new game)\n", item.netname));
		bi::dprint (bi::sprintf (qstr::bloody_s_removed_not_a_bloody, E (item)->netname.bits ()));
		// remove(item);
		bi::remove (Ent (item));
	}
	// remove(self);
	bi::remove (self);
	// };
}

// vr_mg3_weapons.qc:426
void MG3_Bloody_Spawn (Ent self, float xWid, float xBit, game::Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Bloody_Spawn);
	float t0;
	int ternary, ternary_77503, check;
	// self.classname = xWid == WID_SHOTGUN ? "weapon_shotgun" : "weapon_supershotgun"; // (weapon_touch knows it by its class)
	if (xWid == 4.0f)
	{
		ternary = qstr::weapon_shotgun.id ();
	}
	else
	{
		ternary = qstr::weapon_supershotgun.id ();
	}
	self.set (&qfields::classname, game::Str (ternary));
	// impl_weapon_item(xWid == WID_SHOTGUN ? "progs/g_shot0.mdl" : "progs/g_shot.mdl", xWid);
	if (xWid == 4.0f)
	{
		ternary_77503 = qstr::progs_g_shot0_mdl.id ();
	}
	else
	{
		ternary_77503 = qstr::progs_g_shot_mdl.id ();
	}
	qc::impl_weapon_item (self, game::Str (ternary_77503), xWid);
	// if(self.weapon != xWid)
	if (self->weapon != xWid)
	{
		// return; // (removed)
		return;
	}
	// self.netname = xName;
	self.set (&qfields::netname, xName);
	// self.vr_bloody_bit = xBit;
	self.set (&qfields::vr_bloody_bit, xBit);
	// if(self.handtouch == weapon_touch)
	if (self->handtouch == G->weapon_touch)
	{
		// self.handtouch = MG3_Bloody_Touch;
		self.set (&qfields::handtouch, G->MG3_Bloody_Touch);
	}
	// if(MG3_Campaign() && !vr_spawn_live) // (one the toolgun makes stays: vr_spawn_live, vr_walltorch.qc)
	t0 = qc::MG3_Campaign ();
	if (t0 && (!G->vr_spawn_live))
	{
		// entity check = spawn();
		check = bi::spawn ().ofs ();
		// check.owner = self;
		Ent (check).set (&qfields::owner, self);
		// check.think = MG3_Bloody_Check;
		Ent (check).set (&qfields::think, G->MG3_Bloody_Check);
		// check.nextthink = time + 0.5;
		Ent (check).set (&qfields::nextthink, G->time + 0.5f);
	}
	// };
}

// vr_mg3_weapons.qc:451
void MG3_Bloody_Prop (Ent self, float xWid, float xBit, game::Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Bloody_Prop);
	float t0;
	// if(!VR_Pack_WeaponAvailable(xWid)) { remove(self); return; }
	t0 = qc::VR_Pack_WeaponAvailable (xWid);
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.classname = "func_weapon_grabbable";
	self.set (&qfields::classname, qstr::func_weapon_grabbable);
	// self.weapon = xWid;
	self.set (&qfields::weapon, xWid);
	// vr_grab_made = world;
	G->vr_grab_made = G->world;
	// func_weapon_grabbable();
	qc::func_weapon_grabbable (self);
	// if(vr_grab_made)
	if (G->vr_grab_made)
	{
		// vr_grab_made.vr_bloody_bit = xBit;
		G->vr_grab_made.set (&qfields::vr_bloody_bit, xBit);
		// vr_grab_made.netname = xName;
		G->vr_grab_made.set (&qfields::netname, xName);
	}
	// };
}

// vr_mg3_weapons.qc:463
void toolgun_bloody_sg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_bloody_sg);
	// void() toolgun_bloody_sg = { MG3_Bloody_Prop(WID_SHOTGUN, MG3_BLOODY_SG, "Bloody Shotgun"); };
	qc::MG3_Bloody_Prop (self, 4.0f, G->TRUE_, qstr::bloody_shotgun);
}

// vr_mg3_weapons.qc:464
void toolgun_bloody_ssg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_bloody_ssg);
	// void() toolgun_bloody_ssg = { MG3_Bloody_Prop(WID_SUPER_SHOTGUN, MG3_BLOODY_SSG, "Bloody Super Shotgun"); };
	qc::MG3_Bloody_Prop (self, 5.0f, G->VR_ATT_DAGGER_, qstr::bloody_super_shotgun);
}

// vr_mg3_weapons.qc:469
void MG3_Bloody_PropTaken (Ent xProp, Ent xTaker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Bloody_PropTaken);
	float t0;
	int t1 = I (83248); // (read before written on a path: the VM's slot)
	int oldother;
	// if(!xProp.vr_bloody_bit || xTaker.classname != "player")
	t0 = !E (xProp)->vr_bloody_bit;
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (xTaker)->classname, qstr::player));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// MG3_SetBloodyBits(MG3_BloodyBits() | xProp.vr_bloody_bit);
	F (OFS_RETURN) = qc::MG3_BloodyBits ();
	qc::MG3_SetBloodyBits ((float)((int)F (OFS_RETURN) | (int)E (xProp)->vr_bloody_bit));
	// xTaker.ammo_shells = xTaker.ammo_shells + 30;
	xTaker.set (&qfields::ammo_shells, E (xTaker)->ammo_shells + 30.0f);
	// entity oldother = other;
	oldother = G->other.ofs ();
	// other = xTaker;
	G->other = xTaker;
	// bound_other_ammo();
	qc::bound_other_ammo ();
	// other = oldother;
	G->other = Ent (oldother);
	// sprint(xTaker, "$mg3_map2_secret_weapon");
	qc::sprint (xTaker, qstr::mg3_map2_secret_weapon);
	// sprint(xTaker, "\n");
	qc::sprint (xTaker, qstr::nl);
	// dprint(sprintf("bloody: %s prop taken, bloody bits %g, shells %g\n", xProp.netname, MG3_BloodyBits(), xTaker.ammo_shells));
	F (OFS_RETURN) = qc::MG3_BloodyBits ();
	bi::dprint (
	    bi::sprintf (qstr::bloody_s_prop_taken_bloody_bits, E (xProp)->netname.bits (), F (OFS_RETURN), E (xTaker)->ammo_shells));
	// xProp.vr_bloody_bit = 0;
	xProp.set (&qfields::vr_bloody_bit, 0.0f);
	// };
}

/*QUAKED weapon_bloody_sg (0 .5 .8) (-16 -16 0) (16 16 32)
Dawn of the Machine's bloody shotgun: in Dawn of the Machine only in a Bloody Nightmare new game (else gone at once).
Taken: the shotgun and 30 shells, and every shotgun refires in 0.28 s for the rest of the game. "target": fired when taken.
*/
// vr_mg3_weapons.qc:490
void weapon_bloody_sg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_bloody_sg);
	// void() weapon_bloody_sg = { MG3_Bloody_Spawn(WID_SHOTGUN, MG3_BLOODY_SG, "Bloody Shotgun"); };
	qc::MG3_Bloody_Spawn (self, 4.0f, G->TRUE_, qstr::bloody_shotgun);
}

/*QUAKED weapon_bloody_ssg (0 .5 .8) (-16 -16 0) (16 16 32)
Dawn of the Machine's bloody super shotgun: in Dawn of the Machine only in a Bloody Nightmare new game (else gone at
once). Taken: the super shotgun and 30 shells, and every super shotgun fires 28 pellets for the rest of the game.
"target": fired when taken.
*/
// vr_mg3_weapons.qc:497
void weapon_bloody_ssg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_bloody_ssg);
	// void() weapon_bloody_ssg = { MG3_Bloody_Spawn(WID_SUPER_SHOTGUN, MG3_BLOODY_SSG, "Bloody Super Shotgun"); };
	qc::MG3_Bloody_Spawn (self, 5.0f, G->VR_ATT_DAGGER_, qstr::bloody_super_shotgun);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_MG3_Weapons_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_MG3_Weapons_Precache ();
	QCPP_DONEG ();
}
void MG3_SuperAxe_Glow ()
{
	float* const qg = qcvm->globals;
	qc::MG3_SuperAxe_Glow (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void MG3_SuperAxe_EndChain ()
{
	float* const qg = qcvm->globals;
	qc::MG3_SuperAxe_EndChain (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG3_SuperAxe_Strike ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_SuperAxe_Strike (F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2), F (OFS_PARM3));
}
void W_SuperAxeMelee ()
{
	float* const qg = qcvm->globals;
	qc::W_SuperAxeMelee (F (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_SuperAxe_PlayerFrame ()
{
	float* const qg = qcvm->globals;
	qc::MG3_SuperAxe_PlayerFrame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG3_SuperAxe_Touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_SuperAxe_Touch ();
	QCPP_DONEG ();
}
void weapon_superaxe ()
{
	float* const qg = qcvm->globals;
	qc::weapon_superaxe (game::self ());
	QCPP_DONEG ();
}
void MG3_SuperAxe_SpawnAhead ()
{
	float* const qg = qcvm->globals;
	qc::MG3_SuperAxe_SpawnAhead (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_MG3_Weapons_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_MG3_Weapons_Frame ();
	QCPP_DONEG ();
}
void VR_IsMeleeBlow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_IsMeleeBlow (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void MG3_AxeButton_Struck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_AxeButton_Struck (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void MG3_AxeButton_Touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_AxeButton_Touch ();
	QCPP_DONEG ();
}
void func_axe_button ()
{
	float* const qg = qcvm->globals;
	qc::func_axe_button (game::self ());
	QCPP_DONEG ();
}
void MG3_LaserScale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_LaserScale (F (OFS_PARM0));
}
void MG3_BloodyShotgunRefire ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_BloodyShotgunRefire (F (OFS_PARM0));
}
void MG3_Bloody_Touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Bloody_Touch ();
	QCPP_DONEG ();
}
void MG3_Bloody_Check ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Bloody_Check (game::self ());
	QCPP_DONEG ();
}
void MG3_Bloody_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Bloody_Spawn (game::self (), F (OFS_PARM0), F (OFS_PARM1), game::Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void MG3_Bloody_Prop ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Bloody_Prop (game::self (), F (OFS_PARM0), F (OFS_PARM1), game::Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void toolgun_bloody_sg ()
{
	float* const qg = qcvm->globals;
	qc::toolgun_bloody_sg (game::self ());
	QCPP_DONEG ();
}
void toolgun_bloody_ssg ()
{
	float* const qg = qcvm->globals;
	qc::toolgun_bloody_ssg (game::self ());
	QCPP_DONEG ();
}
void MG3_Bloody_PropTaken ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Bloody_PropTaken (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void weapon_bloody_sg ()
{
	float* const qg = qcvm->globals;
	qc::weapon_bloody_sg (game::self ());
	QCPP_DONEG ();
}
void weapon_bloody_ssg ()
{
	float* const qg = qcvm->globals;
	qc::weapon_bloody_ssg (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
