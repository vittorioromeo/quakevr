// vr_mg3_weapons.cpp -- the game code of QuakeC's vr_mg3_weapons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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
constexpr int weapon_touch = 835;
constexpr int button_killed = 2266;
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
	// if(!VR_Pack_WeaponAvailable(WID_SUPERAXE))
	if (!QI (qc::VR_Pack_WeaponAvailable (18.0f)))
	{
		return;
	}
	bi::precache_model (qstr::owned_mg3_progs_v_hammer_mdl);
	bi::precache_model (qstr::owned_mg3_progs_v_hammer_glow);
	if (bi::fileexists (qstr::owned_mg3_progs_g_hammer_mdl) != 0.0f)
	{
		// (the classic pickup: weapon_superaxe)
		bi::precache_model (qstr::owned_mg3_progs_g_hammer_mdl);
	}
	bi::precache_sound (qstr::hipweap_mjolslap_wav);
	bi::precache_sound (qstr::hipweap_mjoltink_wav);
	bi::precache_sound (qstr::hipweap_mjolhit_wav);
}

// vr_mg3_weapons.qc:65
void MG3_SuperAxe_Glow (Ent p, float xHand, float xGlow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperAxe_Glow);
	int ternary;
	if (xGlow != 0.0f)
	{
		ternary = qstr::owned_mg3_progs_v_hammer_glow.id ();
	}
	else
	{
		ternary = qstr::owned_mg3_progs_v_hammer_mdl.id ();
	}
	int m = ternary;
	// if(xHand == cVR_MainHand && p.weapon == WID_SUPERAXE)
	if (xHand == qk::cVR_MainHand && E (p)->weapon == 18.0f)
	{
		p.set (&qfields::weaponmodel, game::Str (m));
		return;
	}
	// else if(xHand == cVR_OffHand && p.weapon2 == WID_SUPERAXE)
	if (xHand == qk::cVR_OffHand && E (p)->weapon2 == 18.0f)
	{
		p.set (&qfields::weaponmodel2, game::Str (m));
	}
}

// vr_mg3_weapons.qc:78
void MG3_SuperAxe_EndChain (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperAxe_EndChain);
	if (E (p)->vr_superaxe_until != 0.0f)
	{
		qc::MG3_SuperAxe_Glow (p, E (p)->vr_superaxe_hand, 0.0f);
	}
	p.set (&qfields::vr_superaxe_until, 0.0f);
	p.set (&qfields::vr_superaxe_mark, G->world);
}

// vr_mg3_weapons.qc:90
float MG3_SuperAxe_Strike (float xHand, Ent xVictim, glm::vec3 xAt, float xDmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperAxe_Strike);
	if (QCPP_SEQ (E (xVictim)->classname, qstr::monster_zombie) || QCPP_SEQ (E (xVictim)->classname, qstr::monster_szombie))
	{
		// MG3: 120 for 40
		xDmg = xDmg * 3.0f;
	}
	else if ((E (xVictim)->health - xDmg) < 0.0f)
	{
		// make sure to gib on an axe kill
		xDmg = xDmg * 2.0f;
	}
	float second = E (G->self)->vr_superaxe_until > G->time;
	if (second && (E (G->self)->vr_superaxe_mark == xVictim) && (E (G->self)->waterlevel < 2.0f) &&
	    (E (G->self)->ammo_cells >= qk::MG3_SUPERAXE_BURST_CELLS))
	{
		qc::MG3_SuperAxe_EndChain (G->self);
		qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, qk::AID_CELLS, qk::MG3_SUPERAXE_BURST_CELLS);
		G->trace_endpos = xAt;
		qc::HIP_SpawnMjolnirBase (game::self (), xHand);
		G->vr_superaxe_bursts = G->vr_superaxe_bursts + 1.0f;
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (
			    bi::sprintf (qstr::superaxe_burst_on_s_hand_g, E (xVictim)->classname.bits (), xHand, E (G->self)->ammo_cells));
		}
		return 1.0f;
	}
	if (second != 0.0f)
	{
		// a second blow: on another, or with no cells, or under water: only its damage
		qc::MG3_SuperAxe_EndChain (G->self);
	}
	else
	{
		game::self ().set (&qfields::vr_superaxe_mark, xVictim);
		game::self ().set (&qfields::vr_superaxe_until,
		                   G->time + qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_superaxe_burst_window)));
		game::self ().set (&qfields::vr_superaxe_hand, xHand);
		if (E (G->self)->ammo_cells >= qk::MG3_SUPERAXE_BURST_CELLS)
		{
			qc::MG3_SuperAxe_Glow (G->self, xHand, 1.0f);
		}
	}
	xVictim.set (&qfields::axhitme, 1.0f);
	// VR_DamageCredit_SetWeapon(self, WID_SUPERAXE);
	qc::VR_DamageCredit_SetWeapon (G->self, 18.0f);
	qc::VR_HitBlood (xVictim, xAt, G->v_forward, xDmg);
	qc::T_Damage_VRMelee (xVictim, G->self, G->self, xDmg);
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::superaxe_s_blow_on_s_1f,
		                         second != 0.0f ? qstr::second.id () : qstr::first.id (),
		                         E (xVictim)->classname.bits (),
		                         xDmg,
		                         xHand));
	}
	return 0.0f;
}

// vr_mg3_weapons.qc:145
void W_SuperAxeMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_SuperAxeMelee);
	float xdmg = qc::VRMeleeDmg (game::self (), xHand, qbi::cvar_hget (G->cvarh_vr_dmg_superaxe));
	if (!QI (qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 12.0f)))
	{
		return;
	}
	glm::vec3 org = G->trace_endpos - (G->v_forward * 4.0f);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// (T_Damage may trace: an explosive box blowing up)
		int victim = G->trace_ent.ofs ();
		qc::VRMeleeHapticByHand (game::self (), xHand);
		qc::MG3_SuperAxe_Strike (xHand, Ent (victim), org, xdmg);
		if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
		{
			float t7 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
			int t90 = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::hipweap_mjolslap_wav, 1.0f).id ();
			qc::VR_SoundVaried (G->self, t7, game::Str (t90), 1.0f, qk::ATTN_NORM);
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		}
		return;
	}
	// a wall or the air: the chain ends (MG3: last_mjolnir_hit = world)
	qc::MG3_SuperAxe_EndChain (G->self);
	// its head's chop (vr_decal_melee)
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, 0.0f);
	if (G->trace_fraction != 1.0f && ((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	                                  (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
	{
		qc::VRMeleeHapticByHand (game::self (), xHand);
		qc::sound (G->self,
		           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
		           qstr::hipweap_mjoltink_wav,
		           1.0f,
		           qk::ATTN_NORM);
		qc::BroadcastGunshotEffect (org);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
	}
}

// vr_mg3_weapons.qc:181
void MG3_SuperAxe_PlayerFrame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperAxe_PlayerFrame);
	float t2 = F (77504); // (read before written on a path: the VM's slot)
	// if(p.vr_superaxe_until && (time >= p.vr_superaxe_until || VRGetEntWeapon(p, p.vr_superaxe_hand) != WID_SUPERAXE ||
	float t0 = E (p)->vr_superaxe_until;
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = G->time >= E (p)->vr_superaxe_until;
		if (!QI (t1))
		{
			t2 = E (p)->vr_superaxe_hand;
			t2 = ((E (p)->weapon * (t2 != 0.0f)) + (E (p)->weapon2 * (t2 == 0.0f))) != 18.0f;
		}
		t1 = t1 || t2 || (E (p)->ammo_cells < qk::MG3_SUPERAXE_BURST_CELLS);
	}
	if (t0 && t1)
	{
		// if(time >= p.vr_superaxe_until || VRGetEntWeapon(p, p.vr_superaxe_hand) != WID_SUPERAXE)
		t0 = G->time >= E (p)->vr_superaxe_until;
		if (!QI (t0))
		{
			t1 = E (p)->vr_superaxe_hand;
			t1 = ((E (p)->weapon * (t1 != 0.0f)) + (E (p)->weapon2 * (t1 == 0.0f))) != 18.0f;
		}
		if (t0 || t1)
		{
			qc::MG3_SuperAxe_EndChain (p);
			// spent below 15: no glow, the chain goes on (no burst)
		}
		else
		{
			qc::MG3_SuperAxe_Glow (p, E (p)->vr_superaxe_hand, 0.0f);
			// if(!VR_Pack_WeaponAvailable(WID_SUPERAXE))
		}
	}
	if (!QI (qc::VR_Pack_WeaponAvailable (18.0f)))
	{
		int oldself = G->self.ofs ();
		G->self = p;
		float h = qk::cVR_OffHand;
		while (frame.turn () && (h <= qk::cVR_MainHand))
		{
			// if(VRGetEntWeapon(p, h) == WID_SUPERAXE)
			if (((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == 18.0f)
			{
				qc::VR_WeaponUtil_EntAddWeapon (p, WID_AXE);
				qc::VRGiveEntWeapon (p, h, WID_AXE, 0.0f, 0.0f);
				qc::W_SetCurrentAmmoFor (game::self (), h);
			}
			h = h + 1.0f;
		}
		G->self = Ent (oldself);
	}
}

// vr_mg3_weapons.qc:215
void MG3_SuperAxe_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperAxe_Touch);
	int taker = G->other.ofs ();
	qc::weapon_touch ();
	if (QCPP_SNE (E (G->self)->model, G->string_null) || QCPP_SNE (E (taker)->classname, qstr::player))
	{
		// not taken
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)128.0f) != 0.0f)
	{
		glm::vec3 from = E (taker)->origin;
		glm::vec3 org = E (taker)->origin;
		org.z = E (taker)->origin.z + E (G->self)->height;
		if (E (G->self)->height < 0.0f)
		{
			org.z = org.z + 1.0f;
		}
		qc::spawn_tdeath (org, Ent (taker));
		bi::setorigin (Ent (taker), org);
		// what the hands carry comes along (vr_carry.qc)
		qc::VR_Carry_Teleported (Ent (taker), from);
		bi::dprint (bi::sprintf (qstr::superaxe_pickup_teleported_its_taker_g, org.z - from.z));
	}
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
	// (an MG3 map's weapon_mjolnir too: weapon_touch knows it by its class)
	self.set (&qfields::classname, qstr::weapon_superaxe);
	if ((float)((int)self->spawnflags & (int)128.0f) && !self->height)
	{
		self.set (&qfields::height, -2048.0f);
	}
	// impl_weapon_item("owned/mg3/progs/g_hammer.mdl", WID_SUPERAXE);
	qc::impl_weapon_item (self, qstr::owned_mg3_progs_g_hammer_mdl, 18.0f);
	if (self->handtouch == game::Fn (fnum::weapon_touch))
	{
		self.set (&qfields::handtouch, game::Fn (fnum::MG3_SuperAxe_Touch));
	}
}

// vr_mg3_weapons.qc:260
void MG3_SuperAxe_SpawnAhead (Ent p, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SuperAxe_SpawnAhead);
	bi::makevectors (E (p)->v_angle);
	glm::vec3 fwd = G->v_forward;
	fwd.z = 0.0f;
	int e = bi::spawn ().ofs ();
	const SelfScope selfScope {Ent (e)};
	glm::vec3 v0 = E (p)->origin;
	glm::vec3 v1 = qbi::normalize (fwd) * xDist;
	bi::setorigin (Ent (e), v0 + v1);
	qc::weapon_superaxe (game::self ());
}

// vr_mg3_weapons.qc:273
void VR_MG3_Weapons_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MG3_Weapons_Frame);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		qc::MG3_SuperAxe_PlayerFrame (Ent (p));
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// vr_mg3_weapons.qc:293
float VR_IsMeleeBlow (Ent xInflictor, Ent xAttacker, float xIsVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_IsMeleeBlow);
	if ((xIsVRMelee || (G->hit_kind == qk::QVR_HITKIND_MELEE)) || (G->hit_kind == qk::QVR_HITKIND_HEADBUTT) ||
	    (G->hit_kind == qk::QVR_HITKIND_BASH) || (G->hit_kind == qk::QVR_HITKIND_SHOVE))
	{
		return 1.0f;
	}
	if ((G->hit_kind == qk::QVR_HITKIND_SHOT) || (G->hit_kind == qk::QVR_HITKIND_SPLASH) ||
	    (G->hit_kind == qk::QVR_HITKIND_BLEED))
	{
		return 0.0f;
	}
	float t1 = xInflictor != G->world;
	return ((xInflictor != xAttacker) && t1) && !E (xInflictor)->vr_grenade && qc::VR_Button_Thrown (xInflictor);
}

// vr_mg3_weapons.qc:308
float MG3_AxeButton_Struck (Ent targ, Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_AxeButton_Struck);
	if (qc::VR_IsMeleeBlow (inflictor, attacker, isVRMelee) != 0.0f)
	{
		G->vr_button_how = qstr::struck;
		return 1.0f;
	}
	if (!(float)((int)E (targ)->spawnflags & (int)1.0f) && QCPP_SEQ (E (attacker)->classname, qstr::player) &&
	    (G->time >= E (targ)->vr_axebtn_msg))
	{
		targ.set (&qfields::vr_axebtn_msg, G->time + 0.5f);
		qc::centerprint (attacker, qstr::mg3_qc_axe_button);
	}
	return 0.0f;
}

// vr_mg3_weapons.qc:324
void MG3_AxeButton_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_AxeButton_Touch);
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		return;
	}
	qc::button_touch_any ();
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
	self.set (&qfields::health, 1.0f);
	qc::func_button (self);
	if (self->th_die == game::Fn (fnum::button_killed))
	{
		self.set (&qfields::touch, game::Fn (fnum::MG3_AxeButton_Touch));
	}
}

// vr_mg3_weapons.qc:358
float MG3_LaserScale (float xLit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_LaserScale);
	float ternary;
	if (!QI (qc::MG3_Campaign ()))
	{
		return 1.0f;
	}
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
	float t90 = qc::MG3_BloodyBits ();
	if ((float)((int)t90 & (int)qk::MG3_BLOODY_SG) != 0.0f)
	{
		return (xNormal * 0.280000001f) / 0.5f;
	}
	return xNormal;
}

// vr_mg3_weapons.qc:393
void MG3_Bloody_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Bloody_Touch);
	int taker = G->other.ofs ();
	qc::weapon_touch ();
	if (QCPP_SNE (E (G->self)->model, G->string_null) || QCPP_SNE (E (taker)->classname, qstr::player))
	{
		// not taken
		return;
	}
	float t90 = qc::MG3_BloodyBits ();
	qc::MG3_SetBloodyBits ((float)((int)t90 | (int)E (G->self)->vr_bloody_bit));
	int t0 = QI (E (taker)->ammo_shells);
	int t1 = QI (30.0f - qc::WeaponIdToInitialAmmoCount (E (G->self)->weapon));
	Ent (taker).set (&qfields::ammo_shells, QF (t0) + qbi::max_ (0.0f, QF (t1)));
	int oldother = G->other.ofs ();
	G->other = Ent (taker);
	qc::bound_other_ammo ();
	G->other = Ent (oldother);
	qc::sprint (Ent (taker), qstr::mg3_map2_secret_weapon);
	// (the string has none)
	qc::sprint (Ent (taker), qstr::nl);
	float t91 = qc::MG3_BloodyBits ();
	bi::dprint (bi::sprintf (qstr::bloody_s_taken_bloody_bits_g, E (G->self)->netname.bits (), t91, E (taker)->ammo_shells));
}

// vr_mg3_weapons.qc:415
void MG3_Bloody_Check (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Bloody_Check);
	int item = self->owner.ofs ();
	if (!(float)((int)G->serverflags & (int)qk::MG3_SF_BN_NEWGAME) && QCPP_SNE (E (item)->model, G->string_null) &&
	    E (item)->vr_bloody_bit)
	{
		bi::dprint (bi::sprintf (qstr::bloody_s_removed_not_a_bloody, E (item)->netname.bits ()));
		bi::remove (Ent (item));
	}
	bi::remove (self);
}

// vr_mg3_weapons.qc:426
void MG3_Bloody_Spawn (Ent self, float xWid, float xBit, game::Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Bloody_Spawn);
	int ternary, ternary_77503;
	// (weapon_touch knows it by its class)
	if (xWid == WID_SHOTGUN)
	{
		ternary = qstr::weapon_shotgun.id ();
	}
	else
	{
		ternary = qstr::weapon_supershotgun.id ();
	}
	self.set (&qfields::classname, game::Str (ternary));
	if (xWid == WID_SHOTGUN)
	{
		ternary_77503 = qstr::progs_g_shot0_mdl.id ();
	}
	else
	{
		ternary_77503 = qstr::progs_g_shot_mdl.id ();
	}
	qc::impl_weapon_item (self, game::Str (ternary_77503), xWid);
	if (self->weapon != xWid)
	{
		// (removed)
		return;
	}
	self.set (&qfields::netname, xName);
	self.set (&qfields::vr_bloody_bit, xBit);
	if (self->handtouch == game::Fn (fnum::weapon_touch))
	{
		self.set (&qfields::handtouch, game::Fn (fnum::MG3_Bloody_Touch));
	}
	// (one the toolgun makes stays: vr_spawn_live, vr_walltorch.qc)
	if (qc::MG3_Campaign () && (!G->vr_spawn_live))
	{
		int check = bi::spawn ().ofs ();
		Ent (check).set (&qfields::owner, self);
		Ent (check).set (&qfields::think, game::Fn (fnum::MG3_Bloody_Check));
		Ent (check).set (&qfields::nextthink, G->time + 0.5f);
	}
}

// vr_mg3_weapons.qc:451
void MG3_Bloody_Prop (Ent self, float xWid, float xBit, game::Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Bloody_Prop);
	if (!QI (qc::VR_Pack_WeaponAvailable (xWid)))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::classname, qstr::func_weapon_grabbable);
	self.set (&qfields::weapon, xWid);
	G->vr_grab_made = G->world;
	qc::func_weapon_grabbable (self);
	if (G->vr_grab_made)
	{
		G->vr_grab_made.set (&qfields::vr_bloody_bit, xBit);
		G->vr_grab_made.set (&qfields::netname, xName);
	}
}

// vr_mg3_weapons.qc:463
void toolgun_bloody_sg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_bloody_sg);
	qc::MG3_Bloody_Prop (self, WID_SHOTGUN, qk::MG3_BLOODY_SG, qstr::bloody_shotgun);
}

// vr_mg3_weapons.qc:464
void toolgun_bloody_ssg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_bloody_ssg);
	qc::MG3_Bloody_Prop (self, WID_SUPER_SHOTGUN, qk::MG3_BLOODY_SSG, qstr::bloody_super_shotgun);
}

// vr_mg3_weapons.qc:469
void MG3_Bloody_PropTaken (Ent xProp, Ent xTaker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Bloody_PropTaken);
	if (!E (xProp)->vr_bloody_bit || QCPP_SNE (E (xTaker)->classname, qstr::player))
	{
		return;
	}
	float t90 = qc::MG3_BloodyBits ();
	qc::MG3_SetBloodyBits ((float)((int)t90 | (int)E (xProp)->vr_bloody_bit));
	xTaker.set (&qfields::ammo_shells, E (xTaker)->ammo_shells + 30.0f);
	int oldother = G->other.ofs ();
	G->other = xTaker;
	qc::bound_other_ammo ();
	G->other = Ent (oldother);
	qc::sprint (xTaker, qstr::mg3_map2_secret_weapon);
	qc::sprint (xTaker, qstr::nl);
	float t91 = qc::MG3_BloodyBits ();
	bi::dprint (
	    bi::sprintf (qstr::bloody_s_prop_taken_bloody_bits, E (xProp)->netname.bits (), t91, E (xTaker)->ammo_shells));
	xProp.set (&qfields::vr_bloody_bit, 0.0f);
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
	qc::MG3_Bloody_Spawn (self, WID_SHOTGUN, qk::MG3_BLOODY_SG, qstr::bloody_shotgun);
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
	qc::MG3_Bloody_Spawn (self, WID_SUPER_SHOTGUN, qk::MG3_BLOODY_SSG, qstr::bloody_super_shotgun);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
