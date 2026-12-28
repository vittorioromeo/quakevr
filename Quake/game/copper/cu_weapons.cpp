// cu_weapons.cpp -- the game code of QuakeC's copper/cu_weapons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/copper_cu_player.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_weapons.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int items = 58;
constexpr int cu_show_hostile = 4307;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_W_Precache = 22064;
constexpr int cu_SuperDamageSound = 22065;
constexpr int cu_W_RankForWeapon = 22066;
constexpr int cu_W_BetterWeapon = 22067;
constexpr int cu_W_HasAmmo = 22068;
constexpr int cu_W_BestWeapon = 22069;
constexpr int cu_W_SelectBestWeapon = 22070;
constexpr int cu_W_SelectBestShotgun = 22071;
constexpr int cu_W_SelectBestNailgun = 22072;
constexpr int cu_W_ChangeWeapon = 22073;
constexpr int cu_W_Next = 22074;
constexpr int cu_W_Prev = 22075;
constexpr int cu_CycleWeaponCommand = 22076;
constexpr int cu_CycleWeaponReverseCommand = 22077;
constexpr int cu_W_SetIdleWeaponFrame = 22078;
constexpr int cu_W_SetCurrentAmmo = 22079;
constexpr int cu_W_ResetWeaponState = 22080;
constexpr int cu_W_SelectLastWeapon = 22081;
constexpr int cu_W_Select = 22082;
constexpr int cu_W_Attack = 22083;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm items_damage3_wav {53834}; // "items/damage3.wav"
constexpr game::StrImm no_weapon_nl {57023}; // "no weapon.\n"
constexpr game::StrImm not_enough_ammo_nl {57024}; // "not enough ammo.\n"
constexpr game::StrImm player_axhit1_wav {61173}; // "player/axhit1.wav"
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm progs_k_spike_mdl {55560}; // "progs/k_spike.mdl"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm progs_v_axe2_mdl {75795}; // "progs/v_axe2.mdl"
constexpr game::StrImm progs_v_axe_mdl {54087}; // "progs/v_axe.mdl"
constexpr game::StrImm progs_v_light_mdl {54119}; // "progs/v_light.mdl"
constexpr game::StrImm progs_v_nail2_mdl {54104}; // "progs/v_nail2.mdl"
constexpr game::StrImm progs_v_nail_mdl {54100}; // "progs/v_nail.mdl"
constexpr game::StrImm progs_v_rock2_mdl {54114}; // "progs/v_rock2.mdl"
constexpr game::StrImm progs_v_rock_mdl {54108}; // "progs/v_rock.mdl"
constexpr game::StrImm progs_v_shot2_mdl {54097}; // "progs/v_shot2.mdl"
constexpr game::StrImm progs_v_shot_mdl {54094}; // "progs/v_shot.mdl"
constexpr game::StrImm weapons_ax1_wav {54512}; // "weapons/ax1.wav"
constexpr game::StrImm weapons_axhit1_wav {75793}; // "weapons/axhit1.wav"
constexpr game::StrImm weapons_axhit2_wav {75794}; // "weapons/axhit2.wav"
constexpr game::StrImm weapons_bounce_wav {54643}; // "weapons/bounce.wav"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_guncock_wav {56970}; // "weapons/guncock.wav"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
constexpr game::StrImm weapons_lstart_wav {57019}; // "weapons/lstart.wav"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
constexpr game::StrImm weapons_ric1_wav {56971}; // "weapons/ric1.wav"
constexpr game::StrImm weapons_ric2_wav {56972}; // "weapons/ric2.wav"
constexpr game::StrImm weapons_ric3_wav {56973}; // "weapons/ric3.wav"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
constexpr game::StrImm weapons_shotgn2_wav {56974}; // "weapons/shotgn2.wav"
constexpr game::StrImm weapons_spike2_wav {56731}; // "weapons/spike2.wav"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_weapons.qc:18
void cu_W_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_Precache);
	// precache_sound ("weapons/r_exp3.wav");
	bi::precache_sound (qstr::weapons_r_exp3_wav);
	// precache_sound ("weapons/rocket1i.wav"); // nailgun
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	// precache_sound ("weapons/sgun1.wav");
	bi::precache_sound (qstr::weapons_sgun1_wav);
	// precache_sound ("weapons/guncock.wav");  // sg
	bi::precache_sound (qstr::weapons_guncock_wav);
	// precache_sound ("weapons/ric1.wav");  // ricochet (used in c code)
	bi::precache_sound (qstr::weapons_ric1_wav);
	// precache_sound ("weapons/ric2.wav");  // ricochet (used in c code)
	bi::precache_sound (qstr::weapons_ric2_wav);
	// precache_sound ("weapons/ric3.wav");  // ricochet (used in c code)
	bi::precache_sound (qstr::weapons_ric3_wav);
	// precache_sound ("weapons/spike2.wav");  // super spikes
	bi::precache_sound (qstr::weapons_spike2_wav);
	// precache_sound ("weapons/tink1.wav");  // spikes tink (used in c code)
	bi::precache_sound (qstr::weapons_tink1_wav);
	// precache_sound ("weapons/grenade.wav");  // grenade launcher
	bi::precache_sound (qstr::weapons_grenade_wav);
	// precache_sound ("weapons/bounce.wav");  // grenade bounce
	bi::precache_sound (qstr::weapons_bounce_wav);
	// precache_sound ("weapons/shotgn2.wav");  // ssg
	bi::precache_sound (qstr::weapons_shotgn2_wav);
	// precache_model2 ("progs/k_spike.mdl");
	bi::precache_model2 (qstr::progs_k_spike_mdl);
	// precache_model ("progs/lavaball.mdl");
	bi::precache_model (qstr::progs_lavaball_mdl);
	// precache_sound ("weapons/lhit.wav");  //lightning
	bi::precache_sound (qstr::weapons_lhit_wav);
	// precache_sound ("weapons/lstart.wav");  //lightning start
	bi::precache_sound (qstr::weapons_lstart_wav);
	// precache_sound ("weapons/ax1.wav");   // ax swoosh
	bi::precache_sound (qstr::weapons_ax1_wav);
	// precache_sound2 ("weapons/axhit1.wav");  // ax hit meat
	bi::precache_sound2 (qstr::weapons_axhit1_wav);
	// precache_sound2 ("weapons/axhit2.wav");  // ax hit meat 2
	bi::precache_sound2 (qstr::weapons_axhit2_wav);
	// precache_sound ("player/axhit1.wav");  // ax hit me
	bi::precache_sound (qstr::player_axhit1_wav);
	// precache_sound ("player/axhit2.wav");  // ax hit world
	bi::precache_sound (qstr::player_axhit2_wav);
	// precache_sound ("zombie/z_hit.wav");
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// precache_model (VR_ModelOr("progs/v_axe2.mdl", "progs/v_axe.mdl"));
	bi::precache_model (game::Str (QI (qc::VR_ModelOr (qstr::progs_v_axe2_mdl, qstr::progs_v_axe_mdl).bits ())));
	// precache_model ("progs/v_shot.mdl");
	bi::precache_model (qstr::progs_v_shot_mdl);
	// precache_model ("progs/v_nail.mdl");
	bi::precache_model (qstr::progs_v_nail_mdl);
	// precache_model ("progs/v_rock.mdl");
	bi::precache_model (qstr::progs_v_rock_mdl);
	// precache_model ("progs/v_shot2.mdl");
	bi::precache_model (qstr::progs_v_shot2_mdl);
	// precache_model ("progs/v_nail2.mdl");
	bi::precache_model (qstr::progs_v_nail2_mdl);
	// precache_model ("progs/v_rock2.mdl");
	bi::precache_model (qstr::progs_v_rock2_mdl);
	// precache_model ("progs/v_light.mdl");
	bi::precache_model (qstr::progs_v_light_mdl);
	// }
}

// copper/cu_weapons.qc:67
void cu_SuperDamageSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SuperDamageSound);
	float t0;
	// if (!cu_has_quad(self)) return;
	t0 = qc::cu_has_quad (self);
	if (!QI (t0))
	{
		return;
	}
	// if (self.cu_super_damage_finished < time + 3) return;
	if (self->cu_super_damage_finished < (G->time + 3.0f))
	{
		return;
	}
	// if (self.cu_super_sound < time)
	if (self->cu_super_sound < G->time)
	{
		// self.cu_super_sound = time + 0.9;
		self.set (&qfields::cu_super_sound, G->time + 0.899999976f);
		// sound (self, cu_CHAN_POWERUP, "items/damage3.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->AID_LAVA_NAILS_, qstr::items_damage3_wav, 1.0f, G->TRUE_);
	}
	// }
}

// copper/cu_weapons.qc:80
float cu_W_RankForWeapon (float cu_w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_RankForWeapon);
	// if (!cu_w)
	if (!QI (cu_w))
	{
		// return 666;
		return 666.0f;
	}
	// if (cu_w == cu_IT_LIGHTNING)
	if (cu_w == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// return 1;
		return 1.0f;
	}
	// if (cu_w == cu_IT_ROCKET_LAUNCHER)
	if (cu_w == G->FL_MONSTER_)
	{
		// return 2;
		return 2.0f;
	}
	// if (cu_w == cu_IT_SUPER_NAILGUN)
	if (cu_w == G->FL_CLIENT_)
	{
		// return 3;
		return 3.0f;
	}
	// if (cu_w == cu_IT_GRENADE_LAUNCHER)
	if (cu_w == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// return 4;
		return 4.0f;
	}
	// if (cu_w == cu_IT_SUPER_SHOTGUN)
	if (cu_w == G->VR_ATT_DAGGER_)
	{
		// return 5;
		return 5.0f;
	}
	// if (cu_w == cu_IT_NAILGUN)
	if (cu_w == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return 6;
		return 6.0f;
	}
	// return 7;
	return 7.0f;
}

// copper/cu_weapons.qc:106
void cu_W_BetterWeapon (Ent cu_e, float cu_new)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_BetterWeapon);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float t0;
	int cu_oself;
	// entity cu_oself = self;
	cu_oself = G->self.ofs ();
	// if (!deathmatch)
	if (!QI (G->deathmatch))
	{
		// if ( (cu_has_quad(cu_e) || cu_has_invis(cu_e)) &&
		t0 = qc::cu_has_quad (cu_e);
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			F (OFS_RETURN) = qc::cu_has_invis (cu_e);
		}
		t0 = t0 || F (OFS_RETURN);
		if (QI (t0))
		{
			// (cu_new == cu_IT_ROCKET_LAUNCHER || cu_new == cu_IT_GRENADE_LAUNCHER))
			t1 = (cu_new == G->FL_MONSTER_) || (cu_new == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		}
		if (t0 && t1)
		{
			// return;
			return;
		}
		// if (cu_e.waterlevel >= 2 && cu_new == cu_IT_LIGHTNING)
		t1 = cu_new == G->QVR_VRBITS0_OFFHAND_RELOADING_;
		if ((E (cu_e)->waterlevel >= 2.0f) && t1)
		{
			// return;
			return;
		}
		// self = cu_e;
	}
	G->self = cu_e;
	// if (!deathmatch || cu_W_RankForWeapon (cu_new) < cu_W_RankForWeapon (self.weapon) )
	t0 = !G->deathmatch;
	if (!QI (t0))
	{
		t1 = qc::cu_W_RankForWeapon (cu_new);
		t1 = t1 < qc::cu_W_RankForWeapon (E (G->self)->weapon);
	}
	if (t0 || t1)
	{
		// cu_W_Select(cu_new);
		qc::cu_W_Select (game::self (), cu_new);
	}
	// self = cu_oself;
	G->self = Ent (cu_oself);
	// }
}

// copper/cu_weapons.qc:126
float cu_W_HasAmmo (Ent self, float cu_weap)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_HasAmmo);
	// if (!cu_weap || cu_weap == cu_IT_AXE) return cu_TRUE;
	if ((!cu_weap) || (cu_weap == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))
	{
		return G->TRUE_;
	}
	// if (cu_weap == cu_IT_SUPER_SHOTGUN) return (self.ammo_shells >= 2);
	if (cu_weap == G->VR_ATT_DAGGER_)
	{
		return self->ammo_shells >= 2.0f;
	}
	// if (cu_weap == cu_IT_SHOTGUN)   return (self.ammo_shells >= 1);
	if (cu_weap == G->TRUE_)
	{
		return self->ammo_shells >= 1.0f;
	}
	// if (cu_weap == cu_IT_NAILGUN)   return (self.ammo_nails >= 1);
	if (cu_weap == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return self->ammo_nails >= 1.0f;
	}
	// if (cu_weap == cu_IT_SUPER_NAILGUN) return (self.ammo_nails >= 2);
	if (cu_weap == G->FL_CLIENT_)
	{
		return self->ammo_nails >= 2.0f;
	}
	// if (cu_weap == cu_IT_LIGHTNING)  return (self.ammo_cells >= 1);
	if (cu_weap == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		return self->ammo_cells >= 1.0f;
	}
	// if (cu_weap == cu_IT_GRENADE_LAUNCHER || cu_weap == cu_IT_ROCKET_LAUNCHER)
	if ((cu_weap == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) || (cu_weap == G->FL_MONSTER_))
	{
		// return (self.ammo_rockets >= 1);
		return self->ammo_rockets >= 1.0f;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_weapons.qc:141
float cu_W_BestWeapon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_BestWeapon);
	float t0, t1;
	// if(self.items & (cu_IT_SUPER_NAILGUN) && cu_W_HasAmmo(cu_IT_SUPER_NAILGUN))
	t0 = (float)((int)self->items & (int)G->FL_CLIENT_);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::cu_W_HasAmmo (self, G->FL_CLIENT_);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return cu_IT_SUPER_NAILGUN;
		return G->FL_CLIENT_;
	}
	// if(self.items & (cu_IT_SUPER_SHOTGUN) && cu_W_HasAmmo (cu_IT_SUPER_SHOTGUN))
	t0 = (float)((int)self->items & (int)G->VR_ATT_DAGGER_);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::cu_W_HasAmmo (self, G->VR_ATT_DAGGER_);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return cu_IT_SUPER_SHOTGUN;
		return G->VR_ATT_DAGGER_;
	}
	// if (self.items & (cu_IT_LIGHTNING) && self.waterlevel <= 1 && cu_W_HasAmmo(cu_IT_LIGHTNING))
	t0 = (float)((int)self->items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->waterlevel <= 1.0f;
	}
	if ((t0 && t1) && qc::cu_W_HasAmmo (self, G->QVR_VRBITS0_OFFHAND_RELOADING_))
	{
		// return cu_IT_LIGHTNING;
		return G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	// if(self.items & (cu_IT_NAILGUN) && cu_W_HasAmmo(cu_IT_NAILGUN))
	t0 = (float)((int)self->items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::cu_W_HasAmmo (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return cu_IT_NAILGUN;
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(self.items & (cu_IT_SHOTGUN) && cu_W_HasAmmo(cu_IT_SHOTGUN))
	t0 = (float)((int)self->items & (int)G->TRUE_);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::cu_W_HasAmmo (self, G->TRUE_);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return cu_IT_SHOTGUN;
		return G->TRUE_;
	}
	// if (self.items & cu_IT_AXE)
	if ((float)((int)self->items & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// return cu_IT_AXE;
		return G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	// if(self.items & (cu_IT_ROCKET_LAUNCHER) && cu_W_HasAmmo(cu_IT_ROCKET_LAUNCHER))
	t0 = (float)((int)self->items & (int)G->FL_MONSTER_);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::cu_W_HasAmmo (self, G->FL_MONSTER_);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return cu_IT_ROCKET_LAUNCHER;
		return G->FL_MONSTER_;
	}
	// if(self.items & (cu_IT_GRENADE_LAUNCHER) && cu_W_HasAmmo (cu_IT_GRENADE_LAUNCHER))
	t0 = (float)((int)self->items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::cu_W_HasAmmo (self, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return cu_IT_GRENADE_LAUNCHER;
		return G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
	}
	// return 0;
	return 0.0f;
}

// copper/cu_weapons.qc:165
void cu_W_SelectBestWeapon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_SelectBestWeapon);
	// cu_W_Select(cu_W_BestWeapon());
	qc::cu_W_Select (self, qc::cu_W_BestWeapon (self));
	// }
}

// copper/cu_weapons.qc:170
void cu_W_SelectBestShotgun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_SelectBestShotgun);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.items & (cu_IT_SHOTGUN|cu_IT_SUPER_SHOTGUN))
	if ((float)((int)self->items & (int)3.0f) != 0.0f)
	{
		// if (!cu_W_Select(cu_IT_SHOTGUN) && !cu_W_Select(cu_IT_SUPER_SHOTGUN))
		t0 = !qc::cu_W_Select (self, G->TRUE_);
		if (QI (t0))
		{
			t1 = !qc::cu_W_Select (self, G->VR_ATT_DAGGER_);
		}
		if (!(t0 && t1))
		{
			return;
		}
		// sprint (self, "not enough ammo.\n");
		qc::sprint (self, qstr::not_enough_ammo_nl);
		// }
		return;
	}
	// sprint(self, "no weapon.\n");
	qc::sprint (self, qstr::no_weapon_nl);
	// }
}

// copper/cu_weapons.qc:183
void cu_W_SelectBestNailgun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_SelectBestNailgun);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.items & (cu_IT_NAILGUN|cu_IT_SUPER_NAILGUN))
	if ((float)((int)self->items & (int)12.0f) != 0.0f)
	{
		// if (!cu_W_Select(cu_IT_NAILGUN) && !cu_W_Select(cu_IT_SUPER_NAILGUN))
		t0 = !qc::cu_W_Select (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		if (QI (t0))
		{
			t1 = !qc::cu_W_Select (self, G->FL_CLIENT_);
		}
		if (!(t0 && t1))
		{
			return;
		}
		// sprint (self, "not enough ammo.\n");
		qc::sprint (self, qstr::not_enough_ammo_nl);
		// }
		return;
	}
	// sprint(self, "no weapon.\n");
	qc::sprint (self, qstr::no_weapon_nl);
	// }
}

// copper/cu_weapons.qc:202
void cu_W_ChangeWeapon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_ChangeWeapon);
	[[maybe_unused]] float cu_it;
	float cu_fl = F (77346); // (read before written on a path: the VM's slot)
	float cu_am;
	// if (self.cu_customflags & cu_CFL_PLUNGE)
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// return;
		return;
	}
	// cu_it = self.items;
	cu_it = self->items;
	// cu_am = 0;
	cu_am = 0.0f;
	// if (self.impulse == 1)
	switch (qcpp_case (self->impulse))
	{
		case 1:
			// cu_fl = cu_IT_AXE;
			cu_fl = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
			// else if (self.impulse == 2)
			break;
		case 2:
			// cu_fl = cu_IT_SHOTGUN;
			cu_fl = G->TRUE_;
			// if (self.ammo_shells < 1)
			if (self->ammo_shells < 1.0f)
			{
				// cu_am = 1;
				cu_am = 1.0f;
			}
			// else if (self.impulse == 3)
			break;
		case 3:
			// cu_fl = cu_IT_SUPER_SHOTGUN;
			cu_fl = G->VR_ATT_DAGGER_;
			// if (self.ammo_shells < 2)
			if (self->ammo_shells < 2.0f)
			{
				// cu_am = 1;
				cu_am = 1.0f;
			}
			// else if (self.impulse == 4)
			break;
		case 4:
			// cu_fl = cu_IT_NAILGUN;
			cu_fl = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// if (self.ammo_nails < 1)
			if (self->ammo_nails < 1.0f)
			{
				// cu_am = 1;
				cu_am = 1.0f;
			}
			// else if (self.impulse == 5)
			break;
		case 5:
			// cu_fl = cu_IT_SUPER_NAILGUN;
			cu_fl = G->FL_CLIENT_;
			// if (self.ammo_nails < 2)
			if (self->ammo_nails < 2.0f)
			{
				// cu_am = 1;
				cu_am = 1.0f;
			}
			// else if (self.impulse == 6)
			break;
		case 6:
			// cu_fl = cu_IT_GRENADE_LAUNCHER;
			cu_fl = G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
			// if (self.ammo_rockets < 1)
			if (self->ammo_rockets < 1.0f)
			{
				// cu_am = 1;
				cu_am = 1.0f;
			}
			// else if (self.impulse == 7)
			break;
		case 7:
			// cu_fl = cu_IT_ROCKET_LAUNCHER;
			cu_fl = G->FL_MONSTER_;
			// if (self.ammo_rockets < 1)
			if (self->ammo_rockets < 1.0f)
			{
				// cu_am = 1;
				cu_am = 1.0f;
			}
			// else if (self.impulse == 8)
			break;
		case 8:
			// cu_fl = cu_IT_LIGHTNING;
			cu_fl = G->QVR_VRBITS0_OFFHAND_RELOADING_;
			// if (self.ammo_cells < 1)
			if (self->ammo_cells < 1.0f)
			{
				// cu_am = 1;
				cu_am = 1.0f;
			}
			// self.impulse = 0;
			break;
	}
	self.set (&qfields::impulse, 0.0f);
	// if (!(self.items & cu_fl))
	if (!QI ((float)((int)self->items & (int)cu_fl)))
	{
		// sprint (self, "no weapon.\n");
		qc::sprint (self, qstr::no_weapon_nl);
		// return;
		return;
	}
	// if (cu_am)
	if (cu_am != 0.0f)
	{
		// sprint (self, "not enough ammo.\n");
		qc::sprint (self, qstr::not_enough_ammo_nl);
		// return;
		return;
	}
	// cu_W_Select(cu_fl);
	qc::cu_W_Select (self, cu_fl);
	// }
}

// copper/cu_weapons.qc:283
float cu_W_Next (float cu_w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_Next);
	// if (cu_w == cu_IT_AXE) return cu_IT_SHOTGUN;
	if (cu_w == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		return G->TRUE_;
	}
	// else if (cu_w == cu_IT_LIGHTNING) return cu_IT_AXE;
	if (cu_w == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		return G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	// else return cu_w * 2;
	return cu_w * 2.0f;
}

// copper/cu_weapons.qc:290
float cu_W_Prev (float cu_w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_Prev);
	// if (cu_w == cu_IT_SHOTGUN) return cu_IT_AXE;
	if (cu_w == G->TRUE_)
	{
		return G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	// else if (cu_w == cu_IT_AXE) return cu_IT_LIGHTNING;
	if (cu_w == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		return G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	// else return cu_w / 2;
	return cu_w / 2.0f;
}

// copper/cu_weapons.qc:298
void cu_CycleWeaponCommand (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CycleWeaponCommand);
	float cu_weap;
	int t0;
	// float cu_weap = self.weapon;
	cu_weap = self->weapon;
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (!cu_weap)
	if (!QI (cu_weap))
	{
		// cu_weap = cu_W_BestWeapon();
		cu_weap = qc::cu_W_BestWeapon (self);
		// else do {
	}
	else
	{
		// cu_weap = cu_W_Next(cu_weap);
	s792614:
		frame.loop ();
		cu_weap = qc::cu_W_Next (cu_weap);
		// if (self.items & cu_weap && cu_W_HasAmmo(cu_weap))
		t0 = QI ((float)((int)self->items & (int)cu_weap));
		if (QF (t0) != 0.0f)
		{
			F (OFS_RETURN) = qc::cu_W_HasAmmo (self, cu_weap);
		}
		if (QF (t0) && F (OFS_RETURN))
		{
			// break;
			// } while (cu_weap != self.weapon);
		}
		else
		{
			if (cu_weap != self->weapon)
				goto s792614;
			// cu_W_Select (cu_weap);
		}
	}
	qc::cu_W_Select (self, cu_weap);
	// }
}

// copper/cu_weapons.qc:313
void cu_CycleWeaponReverseCommand (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CycleWeaponReverseCommand);
	float cu_weap;
	int t0;
	// float cu_weap = self.weapon;
	cu_weap = self->weapon;
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (!cu_weap)
	if (!QI (cu_weap))
	{
		// cu_weap = cu_W_BestWeapon();
		cu_weap = qc::cu_W_BestWeapon (self);
		// else do {
	}
	else
	{
		// cu_weap = cu_W_Prev(cu_weap);
	s792639:
		frame.loop ();
		cu_weap = qc::cu_W_Prev (cu_weap);
		// if (self.items & cu_weap && cu_W_HasAmmo(cu_weap))
		t0 = QI ((float)((int)self->items & (int)cu_weap));
		if (QF (t0) != 0.0f)
		{
			F (OFS_RETURN) = qc::cu_W_HasAmmo (self, cu_weap);
		}
		if (QF (t0) && F (OFS_RETURN))
		{
			// break;
			// } while (cu_weap != self.weapon);
		}
		else
		{
			if (cu_weap != self->weapon)
				goto s792639;
			// cu_W_Select (cu_weap);
		}
	}
	qc::cu_W_Select (self, cu_weap);
	// }
}

// copper/cu_weapons.qc:329
void cu_W_SetIdleWeaponFrame (Ent self)
{
	const FnFrame frame (fnum::cu_W_SetIdleWeaponFrame);
	// self.weaponframe = 0;
	self.set (&qfields::weaponframe, 0.0f);
	// }
}

// copper/cu_weapons.qc:334
void cu_W_SetCurrentAmmo (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_SetCurrentAmmo);
	float t0, t1;
	// self.items = self.items - ( self.items & (cu_IT_SHELLS | cu_IT_NAILS | cu_IT_ROCKETS | cu_IT_CELLS) );
	t0 = self->items - (float)((int)self->items & (int)3840.0f);
	t1 = QF (QCPP_ADDRESS (self, fld::items, 792664));
	QCPP_STOREP (QI (t1), QI (t0));
	// if (self.weapon == cu_IT_SHOTGUN || self.weapon == cu_IT_SUPER_SHOTGUN)
	if (self->weapon == G->TRUE_ || self->weapon == G->VR_ATT_DAGGER_)
	{
		// self.currentammo = self.ammo_shells;
		self.set (&qfields::currentammo, self->ammo_shells);
		// self.items = self.items | cu_IT_SHELLS;
		self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
		// }
		return;
	}
	// else if (self.weapon == cu_IT_NAILGUN || self.weapon == cu_IT_SUPER_NAILGUN)
	if (self->weapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || self->weapon == G->FL_CLIENT_)
	{
		// self.currentammo = self.ammo_nails;
		self.set (&qfields::currentammo, self->ammo_nails);
		// self.items = self.items | cu_IT_NAILS;
		self.set (&qfields::items, (float)((int)self->items | (int)G->FL_ONGROUND_));
		// }
		return;
	}
	// else if (self.weapon == cu_IT_GRENADE_LAUNCHER || self.weapon == cu_IT_ROCKET_LAUNCHER)
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_ || self->weapon == G->FL_MONSTER_)
	{
		// self.currentammo = self.ammo_rockets;
		self.set (&qfields::currentammo, self->ammo_rockets);
		// self.items = self.items | cu_IT_ROCKETS;
		self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		// }
		return;
	}
	// else if (self.weapon == cu_IT_LIGHTNING)
	if (self->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// self.currentammo = self.ammo_cells;
		self.set (&qfields::currentammo, self->ammo_cells);
		// self.items = self.items | cu_IT_CELLS;
		self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
		// }
		return;
	}
	// self.currentammo = 0;
	self.set (&qfields::currentammo, 0.0f);
	// }
}

// copper/cu_weapons.qc:364
void cu_W_ResetWeaponState (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_ResetWeaponState);
	// cu_player_run ();  // get out of any weapon firing states
	game::playFrame (G->cu_player_run, self);
	// self.lip = 0; // reset nailgun barrel cycle
	self.set (&qfields::lip, 0.0f);
	// self.weaponframe = 0;
	self.set (&qfields::weaponframe, 0.0f);
	// if (self.weapon == cu_IT_AXE )
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// self.weaponmodel = VR_ModelOr("progs/v_axe2.mdl", "progs/v_axe.mdl");
		self.set (&qfields::weaponmodel, qc::VR_ModelOr (qstr::progs_v_axe2_mdl, qstr::progs_v_axe_mdl));
		// else if (self.weapon == cu_IT_SHOTGUN)
	}
	else if (self->weapon == G->TRUE_)
	{
		// self.weaponmodel = "progs/v_shot.mdl";
		self.set (&qfields::weaponmodel, qstr::progs_v_shot_mdl);
		// else if (self.weapon == cu_IT_SUPER_SHOTGUN)
	}
	else if (self->weapon == G->VR_ATT_DAGGER_)
	{
		// self.weaponmodel = "progs/v_shot2.mdl";
		self.set (&qfields::weaponmodel, qstr::progs_v_shot2_mdl);
		// else if (self.weapon == cu_IT_NAILGUN)
	}
	else if (self->weapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.weaponmodel = "progs/v_nail.mdl";
		self.set (&qfields::weaponmodel, qstr::progs_v_nail_mdl);
		// else if (self.weapon == cu_IT_SUPER_NAILGUN)
	}
	else if (self->weapon == G->FL_CLIENT_)
	{
		// self.weaponmodel = "progs/v_nail2.mdl";
		self.set (&qfields::weaponmodel, qstr::progs_v_nail2_mdl);
		// else if (self.weapon == cu_IT_GRENADE_LAUNCHER)
	}
	else if (self->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// self.weaponmodel = "progs/v_rock.mdl";
		self.set (&qfields::weaponmodel, qstr::progs_v_rock_mdl);
		// else if (self.weapon == cu_IT_ROCKET_LAUNCHER)
	}
	else if (self->weapon == G->FL_MONSTER_)
	{
		// self.weaponmodel = "progs/v_rock2.mdl";
		self.set (&qfields::weaponmodel, qstr::progs_v_rock2_mdl);
		// else if (self.weapon == cu_IT_LIGHTNING)
	}
	else if (self->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// self.weaponmodel = "progs/v_light.mdl";
		self.set (&qfields::weaponmodel, qstr::progs_v_light_mdl);
		// else
		// self.weaponmodel = cu_string_null;
	}
	else
	{
		self.set (&qfields::weaponmodel, G->cu_string_null);
		// cu_W_SetCurrentAmmo();
	}
	qc::cu_W_SetCurrentAmmo (self);
	// }
}

// copper/cu_weapons.qc:394
void cu_W_SelectLastWeapon (Ent self)
{
	const FnFrame frame (fnum::cu_W_SelectLastWeapon);
	// if (self.cu_attack_state)
	if (self->cu_attack_state != 0.0f)
	{
		// cu_W_Select(self.cu_attack_state);
		qc::cu_W_Select (self, self->cu_attack_state);
	}
	// }
}

// copper/cu_weapons.qc:406
float cu_W_Select (Ent self, float cu_weap)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_Select);
	float t0;
	// if (cu_weap)
	if (cu_weap != 0.0f)
	{
		// if (self.weapon == cu_weap) return cu_TRUE;
		if (self->weapon == cu_weap)
		{
			return G->TRUE_;
		}
		// if ((self.items & cu_weap) == 0) return cu_FALSE;
		if ((float)((int)self->items & (int)cu_weap) == 0.0f)
		{
			return 0.0f;
		}
		// if (!cu_W_HasAmmo(cu_weap)) return cu_FALSE;
		t0 = qc::cu_W_HasAmmo (self, cu_weap);
		if (!QI (t0))
		{
			return 0.0f;
		}
		// self.cu_attack_state = self.weapon;
		self.set (&qfields::cu_attack_state, self->weapon);
	}
	// self.weapon = cu_weap;
	self.set (&qfields::weapon, cu_weap);
	// cu_W_ResetWeaponState();
	qc::cu_W_ResetWeaponState (self);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_weapons.qc:431
void cu_W_Attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_Attack);
	float t0, t1;
	// if (self.weapon && !cu_W_HasAmmo(self.weapon))
	t0 = E (G->self)->weapon;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qc::cu_W_HasAmmo (game::self (), E (G->self)->weapon);
	}
	if (t0 && t1)
	{
		// cu_W_SelectBestWeapon();
		qc::cu_W_SelectBestWeapon (game::self ());
		// if (!self.weapon || self.weapon == cu_IT_AXE)
		if (!E (G->self)->weapon || E (G->self)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
		{
			// sprint (self, "not enough ammo.\n");
			qc::sprint (G->self, qstr::not_enough_ammo_nl);
			// return;
			return;
		}
		// if (self.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO))
	}
	if ((float)((int)E (G->self)->cu_customflags & (int)2112.0f) != 0.0f)
	{
		// return;
		return;
	}
	// makevectors (self.v_angle);   // calculate forward angle for velocity
	bi::makevectors (E (G->self)->v_angle);
	// if (self.weapon == cu_IT_AXE)
	if (E (G->self)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// cu_player_axe();
		qc::cu_player_axe (game::self ());
		// cu_W_AxeSwing();
		qc::cu_W_AxeSwing ();
		// return;
		return;
	}
	// self.cu_show_hostile = time + 1;
	t1 = QF (QCPP_ADDRESS (G->self, fld::cu_show_hostile, 792848));
	QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
	// if (self.weapon == cu_IT_SHOTGUN)
	if (E (G->self)->weapon == G->TRUE_)
	{
		// cu_player_shot1 ();
		game::playFrame (G->cu_player_shot1);
		// cu_W_FireShotgun ();
		qc::cu_W_FireShotgun ();
		// }
		return;
	}
	// else if (self.weapon == cu_IT_SUPER_SHOTGUN)
	if (E (G->self)->weapon == G->VR_ATT_DAGGER_)
	{
		// cu_player_shot1 ();
		game::playFrame (G->cu_player_shot1);
		// cu_W_FireSuperShotgun ();
		qc::cu_W_FireSuperShotgun ();
		// }
		return;
	}
	// else if (self.weapon == cu_IT_NAILGUN || self.weapon == cu_IT_SUPER_NAILGUN)
	if (E (G->self)->weapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || E (G->self)->weapon == G->FL_CLIENT_)
	{
		// cu_player_nail();
		qc::cu_player_nail (game::self ());
		// cu_W_FireSpikes ();
		qc::cu_W_FireSpikes (game::self ());
		// }
		return;
	}
	// else if (self.weapon == cu_IT_GRENADE_LAUNCHER)
	if (E (G->self)->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// cu_player_rocket1();
		game::playFrame (G->cu_player_rocket1);
		// cu_W_FireGrenade();
		qc::cu_W_FireGrenade (game::self ());
		// }
		return;
	}
	// else if (self.weapon == cu_IT_ROCKET_LAUNCHER)
	if (E (G->self)->weapon == G->FL_MONSTER_)
	{
		// cu_player_rocket1();
		game::playFrame (G->cu_player_rocket1);
		// cu_W_FireRocket();
		qc::cu_W_FireRocket (game::self ());
		// }
		return;
	}
	// else if (self.weapon == cu_IT_LIGHTNING)
	if (E (G->self)->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// cu_player_light1();
		game::playFrame (G->cu_player_light1);
		// self.cu_attack_finished = time + 0.1;
		game::self ().set (&qfields::cu_attack_finished, G->time + 0.100000001f);
		// sound (self, cu_CHAN_AUTO, "weapons/lstart.wav", 1, cu_ATTN_NORM);
		qc::sound (G->self, G->cVR_OffHand, qstr::weapons_lstart_wav, 1.0f, G->TRUE_);
	}
	// }
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_W_Precache ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_Precache ();
	QCPP_DONEG ();
}
void cu_SuperDamageSound ()
{
	float* const qg = qcvm->globals;
	qc::cu_SuperDamageSound (game::self ());
	QCPP_DONEG ();
}
void cu_W_RankForWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_W_RankForWeapon (F (OFS_PARM0));
}
void cu_W_BetterWeapon ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_BetterWeapon (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_W_HasAmmo ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_W_HasAmmo (game::self (), F (OFS_PARM0));
}
void cu_W_BestWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_W_BestWeapon (game::self ());
}
void cu_W_SelectBestWeapon ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_SelectBestWeapon (game::self ());
	QCPP_DONEG ();
}
void cu_W_SelectBestShotgun ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_SelectBestShotgun (game::self ());
	QCPP_DONEG ();
}
void cu_W_SelectBestNailgun ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_SelectBestNailgun (game::self ());
	QCPP_DONEG ();
}
void cu_W_ChangeWeapon ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_ChangeWeapon (game::self ());
	QCPP_DONEG ();
}
void cu_W_Next ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_W_Next (F (OFS_PARM0));
}
void cu_W_Prev ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_W_Prev (F (OFS_PARM0));
}
void cu_CycleWeaponCommand ()
{
	float* const qg = qcvm->globals;
	qc::cu_CycleWeaponCommand (game::self ());
	QCPP_DONEG ();
}
void cu_CycleWeaponReverseCommand ()
{
	float* const qg = qcvm->globals;
	qc::cu_CycleWeaponReverseCommand (game::self ());
	QCPP_DONEG ();
}
void cu_W_SetIdleWeaponFrame ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_SetIdleWeaponFrame (game::self ());
	QCPP_DONEG ();
}
void cu_W_SetCurrentAmmo ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_SetCurrentAmmo (game::self ());
	QCPP_DONEG ();
}
void cu_W_ResetWeaponState ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_ResetWeaponState (game::self ());
	QCPP_DONEG ();
}
void cu_W_SelectLastWeapon ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_SelectLastWeapon (game::self ());
	QCPP_DONEG ();
}
void cu_W_Select ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_W_Select (game::self (), F (OFS_PARM0));
}
void cu_W_Attack ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_Attack ();
	QCPP_DONEG ();
}
} // namespace qct
