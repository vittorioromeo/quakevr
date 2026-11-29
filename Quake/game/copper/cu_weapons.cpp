// cu_weapons.cpp -- the game code of QuakeC's copper/cu_weapons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_super_sound = 4302;
constexpr int impulse = 68;
constexpr int weaponframe = 52;
constexpr int items = 58;
constexpr int currentammo = 53;
constexpr int lip = 528;
constexpr int weaponmodel = 51;
constexpr int cu_attack_state = 4293;
constexpr int weapon = 50;
constexpr int cu_show_hostile = 4307;
constexpr int cu_attack_finished = 4290;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_weapons.qc:18
void cu_W_Precache ()
{
	QCPP_ENTERF(22064, 2);
	// precache_sound ("weapons/r_exp3.wav");
	I(OFS_PARM0) = QSTR(55479, "weapons/r_exp3.wav");
	QCPP_BUILTIN(792183, 1, 18); // precache_sound
	// precache_sound ("weapons/rocket1i.wav"); // nailgun
	I(OFS_PARM0) = QSTR(56734, "weapons/rocket1i.wav");
	QCPP_BUILTIN(792185, 1, 18); // precache_sound
	// precache_sound ("weapons/sgun1.wav");
	I(OFS_PARM0) = QSTR(56730, "weapons/sgun1.wav");
	QCPP_BUILTIN(792187, 1, 18); // precache_sound
	// precache_sound ("weapons/guncock.wav");  // sg
	I(OFS_PARM0) = QSTR(56963, "weapons/guncock.wav");
	QCPP_BUILTIN(792189, 1, 18); // precache_sound
	// precache_sound ("weapons/ric1.wav");  // ricochet (used in c code)
	I(OFS_PARM0) = QSTR(56964, "weapons/ric1.wav");
	QCPP_BUILTIN(792191, 1, 18); // precache_sound
	// precache_sound ("weapons/ric2.wav");  // ricochet (used in c code)
	I(OFS_PARM0) = QSTR(56965, "weapons/ric2.wav");
	QCPP_BUILTIN(792193, 1, 18); // precache_sound
	// precache_sound ("weapons/ric3.wav");  // ricochet (used in c code)
	I(OFS_PARM0) = QSTR(56966, "weapons/ric3.wav");
	QCPP_BUILTIN(792195, 1, 18); // precache_sound
	// precache_sound ("weapons/spike2.wav");  // super spikes
	I(OFS_PARM0) = QSTR(56724, "weapons/spike2.wav");
	QCPP_BUILTIN(792197, 1, 18); // precache_sound
	// precache_sound ("weapons/tink1.wav");  // spikes tink (used in c code)
	I(OFS_PARM0) = QSTR(54596, "weapons/tink1.wav");
	QCPP_BUILTIN(792199, 1, 18); // precache_sound
	// precache_sound ("weapons/grenade.wav");  // grenade launcher
	I(OFS_PARM0) = QSTR(56871, "weapons/grenade.wav");
	QCPP_BUILTIN(792201, 1, 18); // precache_sound
	// precache_sound ("weapons/bounce.wav");  // grenade bounce
	I(OFS_PARM0) = QSTR(54636, "weapons/bounce.wav");
	QCPP_BUILTIN(792203, 1, 18); // precache_sound
	// precache_sound ("weapons/shotgn2.wav");  // ssg
	I(OFS_PARM0) = QSTR(56967, "weapons/shotgn2.wav");
	QCPP_BUILTIN(792205, 1, 18); // precache_sound
	// precache_model2 ("progs/k_spike.mdl");
	I(OFS_PARM0) = QSTR(55553, "progs/k_spike.mdl");
	QCPP_BUILTIN(792207, 1, 51); // precache_model2
	// precache_model ("progs/lavaball.mdl");
	I(OFS_PARM0) = QSTR(56714, "progs/lavaball.mdl");
	QCPP_BUILTIN(792209, 1, 19); // precache_model
	// precache_sound ("weapons/lhit.wav");  //lightning
	I(OFS_PARM0) = QSTR(57005, "weapons/lhit.wav");
	QCPP_BUILTIN(792211, 1, 18); // precache_sound
	// precache_sound ("weapons/lstart.wav");  //lightning start
	I(OFS_PARM0) = QSTR(57012, "weapons/lstart.wav");
	QCPP_BUILTIN(792213, 1, 18); // precache_sound
	// precache_sound ("weapons/ax1.wav");   // ax swoosh
	I(OFS_PARM0) = QSTR(54505, "weapons/ax1.wav");
	QCPP_BUILTIN(792215, 1, 18); // precache_sound
	// precache_sound2 ("weapons/axhit1.wav");  // ax hit meat
	I(OFS_PARM0) = QSTR(75786, "weapons/axhit1.wav");
	QCPP_BUILTIN(792217, 1, 52); // precache_sound2
	// precache_sound2 ("weapons/axhit2.wav");  // ax hit meat 2
	I(OFS_PARM0) = QSTR(75787, "weapons/axhit2.wav");
	QCPP_BUILTIN(792219, 1, 52); // precache_sound2
	// precache_sound ("player/axhit1.wav");  // ax hit me
	I(OFS_PARM0) = QSTR(61166, "player/axhit1.wav");
	QCPP_BUILTIN(792221, 1, 18); // precache_sound
	// precache_sound ("player/axhit2.wav");  // ax hit world
	I(OFS_PARM0) = QSTR(53740, "player/axhit2.wav");
	QCPP_BUILTIN(792223, 1, 18); // precache_sound
	// precache_sound ("zombie/z_hit.wav");
	I(OFS_PARM0) = QSTR(55616, "zombie/z_hit.wav");
	QCPP_BUILTIN(792225, 1, 18); // precache_sound
	// precache_model (VR_ModelOr("progs/v_axe2.mdl", "progs/v_axe.mdl"));
	I(OFS_PARM0) = QSTR(75788, "progs/v_axe2.mdl");
	I(OFS_PARM1) = QSTR(54080, "progs/v_axe.mdl");
	QCPP_CALL(792228, 2, qct::VR_ModelOr);
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_BUILTIN(792230, 1, 19); // precache_model
	// precache_model ("progs/v_shot.mdl");
	I(OFS_PARM0) = QSTR(54087, "progs/v_shot.mdl");
	QCPP_BUILTIN(792232, 1, 19); // precache_model
	// precache_model ("progs/v_nail.mdl");
	I(OFS_PARM0) = QSTR(54093, "progs/v_nail.mdl");
	QCPP_BUILTIN(792234, 1, 19); // precache_model
	// precache_model ("progs/v_rock.mdl");
	I(OFS_PARM0) = QSTR(54101, "progs/v_rock.mdl");
	QCPP_BUILTIN(792236, 1, 19); // precache_model
	// precache_model ("progs/v_shot2.mdl");
	I(OFS_PARM0) = QSTR(54090, "progs/v_shot2.mdl");
	QCPP_BUILTIN(792238, 1, 19); // precache_model
	// precache_model ("progs/v_nail2.mdl");
	I(OFS_PARM0) = QSTR(54097, "progs/v_nail2.mdl");
	QCPP_BUILTIN(792240, 1, 19); // precache_model
	// precache_model ("progs/v_rock2.mdl");
	I(OFS_PARM0) = QSTR(54107, "progs/v_rock2.mdl");
	QCPP_BUILTIN(792242, 1, 19); // precache_model
	// precache_model ("progs/v_light.mdl");
	I(OFS_PARM0) = QSTR(54112, "progs/v_light.mdl");
	QCPP_BUILTIN(792244, 1, 19); // precache_model
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:67
void cu_SuperDamageSound ()
{
	QCPP_ENTERF(22065, 2);
	float t0;
	// if (!cu_has_quad(self)) return;
	t0 = qc::cu_has_quad(G->self);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.cu_super_damage_finished < time + 3) return;
	if (E(G->self)->cu_super_damage_finished < (G->time + 3.0f))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.cu_super_sound < time)
	if (E(G->self)->cu_super_sound < G->time)
	{
		// self.cu_super_sound = time + 0.9;
		QSETF(G->self, fld::cu_super_sound, 792260, G->time + 0.899999976f);
		// sound (self, cu_CHAN_POWERUP, "items/damage3.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->AID_LAVA_NAILS_, QSTR(53827, "items/damage3.wav"), 1.0f, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:80
float cu_W_RankForWeapon (float cu_w)
{
	QCPP_ENTERF(22066, 1);
	// if (!cu_w)
	if (!QI(cu_w))
	{
		// return 666;
		return QRET(666.0f);
	}
	// if (cu_w == cu_IT_LIGHTNING)
	if (cu_w == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// return 1;
		return QRET(1.0f);
	}
	// if (cu_w == cu_IT_ROCKET_LAUNCHER)
	if (cu_w == G->FL_MONSTER_)
	{
		// return 2;
		return QRET(2.0f);
	}
	// if (cu_w == cu_IT_SUPER_NAILGUN)
	if (cu_w == G->FL_CLIENT_)
	{
		// return 3;
		return QRET(3.0f);
	}
	// if (cu_w == cu_IT_GRENADE_LAUNCHER)
	if (cu_w == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// return 4;
		return QRET(4.0f);
	}
	// if (cu_w == cu_IT_SUPER_SHOTGUN)
	if (cu_w == G->VR_ATT_DAGGER_)
	{
		// return 5;
		return QRET(5.0f);
	}
	// if (cu_w == cu_IT_NAILGUN)
	if (cu_w == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return 6;
		return QRET(6.0f);
	}
	// return 7;
	return QRET(7.0f);
}

// copper/cu_weapons.qc:106
void cu_W_BetterWeapon (int cu_e, float cu_new)
{
	QCPP_ENTERF(22067, 2);
	float t1 = F(77486); // (read before written on a path: the VM's slot)
	float t0;
	int cu_oself;
	// entity cu_oself = self;
	cu_oself = G->self;
	// if (!deathmatch)
	if (!QI(G->deathmatch))
	{
		// if ( (cu_has_quad(cu_e) || cu_has_invis(cu_e)) &&
		t0 = qc::cu_has_quad(cu_e);
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			F(OFS_RETURN) = qc::cu_has_invis(cu_e);
		}
		t0 = t0 || F(OFS_RETURN);
		if (QI(t0))
		{
			// (cu_new == cu_IT_ROCKET_LAUNCHER || cu_new == cu_IT_GRENADE_LAUNCHER))
			t1 = (cu_new == G->FL_MONSTER_) || (cu_new == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		}
		if (t0 && t1)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if (cu_e.waterlevel >= 2 && cu_new == cu_IT_LIGHTNING)
		t1 = cu_new == G->QVR_VRBITS0_OFFHAND_RELOADING_;
		if ((E(cu_e)->waterlevel >= 2.0f) && t1)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// self = cu_e;
	}
	G->self = cu_e;
	// if (!deathmatch || cu_W_RankForWeapon (cu_new) < cu_W_RankForWeapon (self.weapon) )
	t0 = !G->deathmatch;
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::cu_W_RankForWeapon(cu_new);
		t1 = F(OFS_RETURN);
		t1 = t1 < qc::cu_W_RankForWeapon(E(G->self)->weapon);
	}
	if (t0 || t1)
	{
		// cu_W_Select(cu_new);
		qc::cu_W_Select(cu_new);
	}
	// self = cu_oself;
	G->self = cu_oself;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:126
float cu_W_HasAmmo (float cu_weap)
{
	QCPP_ENTERF(22068, 4);
	// if (!cu_weap || cu_weap == cu_IT_AXE) return cu_TRUE;
	if ((!cu_weap) || (cu_weap == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))
	{
		return QRET(G->TRUE_);
	}
	// if (cu_weap == cu_IT_SUPER_SHOTGUN) return (self.ammo_shells >= 2);
	if (cu_weap == G->VR_ATT_DAGGER_)
	{
		return QRET(E(G->self)->ammo_shells >= 2.0f);
	}
	// if (cu_weap == cu_IT_SHOTGUN)   return (self.ammo_shells >= 1);
	if (cu_weap == G->TRUE_)
	{
		return QRET(E(G->self)->ammo_shells >= 1.0f);
	}
	// if (cu_weap == cu_IT_NAILGUN)   return (self.ammo_nails >= 1);
	if (cu_weap == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QRET(E(G->self)->ammo_nails >= 1.0f);
	}
	// if (cu_weap == cu_IT_SUPER_NAILGUN) return (self.ammo_nails >= 2);
	if (cu_weap == G->FL_CLIENT_)
	{
		return QRET(E(G->self)->ammo_nails >= 2.0f);
	}
	// if (cu_weap == cu_IT_LIGHTNING)  return (self.ammo_cells >= 1);
	if (cu_weap == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		return QRET(E(G->self)->ammo_cells >= 1.0f);
	}
	// if (cu_weap == cu_IT_GRENADE_LAUNCHER || cu_weap == cu_IT_ROCKET_LAUNCHER)
	if ((cu_weap == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) || (cu_weap == G->FL_MONSTER_))
	{
		// return (self.ammo_rockets >= 1);
		return QRET(E(G->self)->ammo_rockets >= 1.0f);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_weapons.qc:141
float cu_W_BestWeapon ()
{
	QCPP_ENTERF(22069, 4);
	float t0, t1;
	// if(self.items & (cu_IT_SUPER_NAILGUN) && cu_W_HasAmmo(cu_IT_SUPER_NAILGUN))
	t0 = (float)((int)E(G->self)->items & (int)G->FL_CLIENT_);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_W_HasAmmo(G->FL_CLIENT_);
	}
	if (t0 && F(OFS_RETURN))
	{
		// return cu_IT_SUPER_NAILGUN;
		return QRET(G->FL_CLIENT_);
	}
	// if(self.items & (cu_IT_SUPER_SHOTGUN) && cu_W_HasAmmo (cu_IT_SUPER_SHOTGUN))
	t0 = (float)((int)E(G->self)->items & (int)G->VR_ATT_DAGGER_);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_W_HasAmmo(G->VR_ATT_DAGGER_);
	}
	if (t0 && F(OFS_RETURN))
	{
		// return cu_IT_SUPER_SHOTGUN;
		return QRET(G->VR_ATT_DAGGER_);
	}
	// if (self.items & (cu_IT_LIGHTNING) && self.waterlevel <= 1 && cu_W_HasAmmo(cu_IT_LIGHTNING))
	t0 = (float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->waterlevel <= 1.0f;
	}
	if ((t0 && t1) && qc::cu_W_HasAmmo(G->QVR_VRBITS0_OFFHAND_RELOADING_))
	{
		// return cu_IT_LIGHTNING;
		return QRET(G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	// if(self.items & (cu_IT_NAILGUN) && cu_W_HasAmmo(cu_IT_NAILGUN))
	t0 = (float)((int)E(G->self)->items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_W_HasAmmo(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (t0 && F(OFS_RETURN))
	{
		// return cu_IT_NAILGUN;
		return QRET(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if(self.items & (cu_IT_SHOTGUN) && cu_W_HasAmmo(cu_IT_SHOTGUN))
	t0 = (float)((int)E(G->self)->items & (int)G->TRUE_);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_W_HasAmmo(G->TRUE_);
	}
	if (t0 && F(OFS_RETURN))
	{
		// return cu_IT_SHOTGUN;
		return QRET(G->TRUE_);
	}
	// if (self.items & cu_IT_AXE)
	if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// return cu_IT_AXE;
		return QRET(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// if(self.items & (cu_IT_ROCKET_LAUNCHER) && cu_W_HasAmmo(cu_IT_ROCKET_LAUNCHER))
	t0 = (float)((int)E(G->self)->items & (int)G->FL_MONSTER_);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_W_HasAmmo(G->FL_MONSTER_);
	}
	if (t0 && F(OFS_RETURN))
	{
		// return cu_IT_ROCKET_LAUNCHER;
		return QRET(G->FL_MONSTER_);
	}
	// if(self.items & (cu_IT_GRENADE_LAUNCHER) && cu_W_HasAmmo (cu_IT_GRENADE_LAUNCHER))
	t0 = (float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_W_HasAmmo(G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (t0 && F(OFS_RETURN))
	{
		// return cu_IT_GRENADE_LAUNCHER;
		return QRET(G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	// return 0;
	return QRET(0.0f);
}

// copper/cu_weapons.qc:165
void cu_W_SelectBestWeapon ()
{
	QCPP_ENTERF(22070, 1);
	// cu_W_Select(cu_W_BestWeapon());
	QCPP_CALL(792439, 0, qct::cu_W_BestWeapon);
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_CALL(792441, 1, qct::cu_W_Select);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:170
void cu_W_SelectBestShotgun ()
{
	QCPP_ENTERF(22071, 4);
	float t1 = F(87855); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.items & (cu_IT_SHOTGUN|cu_IT_SUPER_SHOTGUN))
	if ((float)((int)E(G->self)->items & (int)3.0f) != 0.0f)
	{
		// if (!cu_W_Select(cu_IT_SHOTGUN) && !cu_W_Select(cu_IT_SUPER_SHOTGUN))
		t0 = !qc::cu_W_Select(G->TRUE_);
		if (QI(t0))
		{
			t1 = !qc::cu_W_Select(G->VR_ATT_DAGGER_);
		}
		if (!(t0 && t1)) goto s792463;
		// sprint (self, "not enough ammo.\n");
		qc::sprint(G->self, QSTR(57017, "not enough ammo.\n"));
		// }
		QCPP_LEAVE(); return;
	}
	// sprint(self, "no weapon.\n");
	qc::sprint(G->self, QSTR(57016, "no weapon.\n"));
	// }
s792463:
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:183
void cu_W_SelectBestNailgun ()
{
	QCPP_ENTERF(22072, 4);
	float t1 = F(87855); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.items & (cu_IT_NAILGUN|cu_IT_SUPER_NAILGUN))
	if ((float)((int)E(G->self)->items & (int)12.0f) != 0.0f)
	{
		// if (!cu_W_Select(cu_IT_NAILGUN) && !cu_W_Select(cu_IT_SUPER_NAILGUN))
		t0 = !qc::cu_W_Select(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		if (QI(t0))
		{
			t1 = !qc::cu_W_Select(G->FL_CLIENT_);
		}
		if (!(t0 && t1)) goto s792484;
		// sprint (self, "not enough ammo.\n");
		qc::sprint(G->self, QSTR(57017, "not enough ammo.\n"));
		// }
		QCPP_LEAVE(); return;
	}
	// sprint(self, "no weapon.\n");
	qc::sprint(G->self, QSTR(57016, "no weapon.\n"));
	// }
s792484:
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:202
void cu_W_ChangeWeapon ()
{
	QCPP_ENTERF(22073, 4);
	[[maybe_unused]] float cu_it;
	float cu_fl = F(77329); // (read before written on a path: the VM's slot)
	float cu_am;
	// if (self.cu_customflags & cu_CFL_PLUNGE)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_it = self.items;
	cu_it = E(G->self)->items;
	// cu_am = 0;
	cu_am = 0.0f;
	// if (self.impulse == 1)
	switch (qcpp_case(E(G->self)->impulse))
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
		if (E(G->self)->ammo_shells < 1.0f)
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
		if (E(G->self)->ammo_shells < 2.0f)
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
		if (E(G->self)->ammo_nails < 1.0f)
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
		if (E(G->self)->ammo_nails < 2.0f)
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
		if (E(G->self)->ammo_rockets < 1.0f)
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
		if (E(G->self)->ammo_rockets < 1.0f)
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
		if (E(G->self)->ammo_cells < 1.0f)
		{
			// cu_am = 1;
			cu_am = 1.0f;
		}
		// self.impulse = 0;
		break;
	}
	QSETF(G->self, fld::impulse, 792559, 0.0f);
	// if (!(self.items & cu_fl))
	if (!QI((float)((int)E(G->self)->items & (int)cu_fl)))
	{
		// sprint (self, "no weapon.\n");
		qc::sprint(G->self, QSTR(57016, "no weapon.\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_am)
	if (cu_am != 0.0f)
	{
		// sprint (self, "not enough ammo.\n");
		qc::sprint(G->self, QSTR(57017, "not enough ammo.\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_W_Select(cu_fl);
	qc::cu_W_Select(cu_fl);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:283
float cu_W_Next (float cu_w)
{
	QCPP_ENTERF(22074, 2);
	// if (cu_w == cu_IT_AXE) return cu_IT_SHOTGUN;
	if (cu_w == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		return QRET(G->TRUE_);
	}
	// else if (cu_w == cu_IT_LIGHTNING) return cu_IT_AXE;
	if (cu_w == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		return QRET(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// else return cu_w * 2;
	return QRET(cu_w * 2.0f);
}

// copper/cu_weapons.qc:290
float cu_W_Prev (float cu_w)
{
	QCPP_ENTERF(22075, 2);
	// if (cu_w == cu_IT_SHOTGUN) return cu_IT_AXE;
	if (cu_w == G->TRUE_)
	{
		return QRET(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// else if (cu_w == cu_IT_AXE) return cu_IT_LIGHTNING;
	if (cu_w == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		return QRET(G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	// else return cu_w / 2;
	return QRET(cu_w / 2.0f);
}

// copper/cu_weapons.qc:298
void cu_CycleWeaponCommand ()
{
	QCPP_ENTERF(22076, 4);
	float cu_weap;
	int t0;
	// float cu_weap = self.weapon;
	cu_weap = E(G->self)->weapon;
	// self.impulse = 0;
	QSETF(G->self, fld::impulse, 792594, 0.0f);
	// if (!cu_weap)
	if (!QI(cu_weap))
	{
		// cu_weap = cu_W_BestWeapon();
		cu_weap = qc::cu_W_BestWeapon();
		// else do {
		goto s792615;
	}
	// cu_weap = cu_W_Next(cu_weap);
s792600:
	QCPP_LOOP(2);
	cu_weap = qc::cu_W_Next(cu_weap);
	// if (self.items & cu_weap && cu_W_HasAmmo(cu_weap))
	t0 = QI((float)((int)E(G->self)->items & (int)cu_weap));
	if (QF(t0) != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_W_HasAmmo(cu_weap);
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// break;
		// } while (cu_weap != self.weapon);
	}
	else
	{
		if (cu_weap != E(G->self)->weapon) goto s792600;
		// cu_W_Select (cu_weap);
	}
s792615:
	qc::cu_W_Select(cu_weap);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:313
void cu_CycleWeaponReverseCommand ()
{
	QCPP_ENTERF(22077, 4);
	float cu_weap;
	int t0;
	// float cu_weap = self.weapon;
	cu_weap = E(G->self)->weapon;
	// self.impulse = 0;
	QSETF(G->self, fld::impulse, 792619, 0.0f);
	// if (!cu_weap)
	if (!QI(cu_weap))
	{
		// cu_weap = cu_W_BestWeapon();
		cu_weap = qc::cu_W_BestWeapon();
		// else do {
		goto s792640;
	}
	// cu_weap = cu_W_Prev(cu_weap);
s792625:
	QCPP_LOOP(2);
	cu_weap = qc::cu_W_Prev(cu_weap);
	// if (self.items & cu_weap && cu_W_HasAmmo(cu_weap))
	t0 = QI((float)((int)E(G->self)->items & (int)cu_weap));
	if (QF(t0) != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_W_HasAmmo(cu_weap);
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// break;
		// } while (cu_weap != self.weapon);
	}
	else
	{
		if (cu_weap != E(G->self)->weapon) goto s792625;
		// cu_W_Select (cu_weap);
	}
s792640:
	qc::cu_W_Select(cu_weap);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:329
void cu_W_SetIdleWeaponFrame ()
{
	QCPP_ENTERF(22078, 3);
	// self.weaponframe = 0;
	QSETF(G->self, fld::weaponframe, 792643, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:334
void cu_W_SetCurrentAmmo ()
{
	QCPP_ENTERF(22079, 9);
	float t0, t1;
	// self.items = self.items - ( self.items & (cu_IT_SHELLS | cu_IT_NAILS | cu_IT_ROCKETS | cu_IT_CELLS) );
	t0 = E(G->self)->items - (float)((int)E(G->self)->items & (int)3840.0f);
	t1 = QF(QCPP_ADDRESS(G->self, fld::items, 792650));
	QCPP_STOREP(QI(t1), QI(t0));
	// if (self.weapon == cu_IT_SHOTGUN || self.weapon == cu_IT_SUPER_SHOTGUN)
	if (E(G->self)->weapon == G->TRUE_ || E(G->self)->weapon == G->VR_ATT_DAGGER_)
	{
		// self.currentammo = self.ammo_shells;
		QSETF(G->self, fld::currentammo, 792660, E(G->self)->ammo_shells);
		// self.items = self.items | cu_IT_SHELLS;
		QSETF(G->self, fld::items, 792664, (float)((int)E(G->self)->items | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.weapon == cu_IT_NAILGUN || self.weapon == cu_IT_SUPER_NAILGUN)
	if (E(G->self)->weapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || E(G->self)->weapon == G->FL_CLIENT_)
	{
		// self.currentammo = self.ammo_nails;
		QSETF(G->self, fld::currentammo, 792675, E(G->self)->ammo_nails);
		// self.items = self.items | cu_IT_NAILS;
		QSETF(G->self, fld::items, 792679, (float)((int)E(G->self)->items | (int)G->FL_ONGROUND_));
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.weapon == cu_IT_GRENADE_LAUNCHER || self.weapon == cu_IT_ROCKET_LAUNCHER)
	if (E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_ || E(G->self)->weapon == G->FL_MONSTER_)
	{
		// self.currentammo = self.ammo_rockets;
		QSETF(G->self, fld::currentammo, 792690, E(G->self)->ammo_rockets);
		// self.items = self.items | cu_IT_ROCKETS;
		QSETF(G->self, fld::items, 792694, (float)((int)E(G->self)->items | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.weapon == cu_IT_LIGHTNING)
	if (E(G->self)->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// self.currentammo = self.ammo_cells;
		QSETF(G->self, fld::currentammo, 792701, E(G->self)->ammo_cells);
		// self.items = self.items | cu_IT_CELLS;
		QSETF(G->self, fld::items, 792705, (float)((int)E(G->self)->items | (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
		// }
		QCPP_LEAVE(); return;
	}
	// self.currentammo = 0;
	QSETF(G->self, fld::currentammo, 792708, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:364
void cu_W_ResetWeaponState ()
{
	QCPP_ENTERF(22080, 1);
	// cu_player_run ();  // get out of any weapon firing states
	qc::cu_player_run();
	// self.lip = 0; // reset nailgun barrel cycle
	QSETF(G->self, fld::lip, 792712, 0.0f);
	// self.weaponframe = 0;
	QSETF(G->self, fld::weaponframe, 792714, 0.0f);
	// if (self.weapon == cu_IT_AXE )
	if (E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// self.weaponmodel = VR_ModelOr("progs/v_axe2.mdl", "progs/v_axe.mdl");
		I(OFS_RETURN) = qc::VR_ModelOr(QSTR(75788, "progs/v_axe2.mdl"), QSTR(54080, "progs/v_axe.mdl"));
		QSETI(G->self, fld::weaponmodel, 792722, I(OFS_RETURN));
		// else if (self.weapon == cu_IT_SHOTGUN)
	}
	else if (E(G->self)->weapon == G->TRUE_)
	{
		// self.weaponmodel = "progs/v_shot.mdl";
		QSETI(G->self, fld::weaponmodel, 792728, QSTR(54087, "progs/v_shot.mdl"));
		// else if (self.weapon == cu_IT_SUPER_SHOTGUN)
	}
	else if (E(G->self)->weapon == G->VR_ATT_DAGGER_)
	{
		// self.weaponmodel = "progs/v_shot2.mdl";
		QSETI(G->self, fld::weaponmodel, 792734, QSTR(54090, "progs/v_shot2.mdl"));
		// else if (self.weapon == cu_IT_NAILGUN)
	}
	else if (E(G->self)->weapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.weaponmodel = "progs/v_nail.mdl";
		QSETI(G->self, fld::weaponmodel, 792740, QSTR(54093, "progs/v_nail.mdl"));
		// else if (self.weapon == cu_IT_SUPER_NAILGUN)
	}
	else if (E(G->self)->weapon == G->FL_CLIENT_)
	{
		// self.weaponmodel = "progs/v_nail2.mdl";
		QSETI(G->self, fld::weaponmodel, 792746, QSTR(54097, "progs/v_nail2.mdl"));
		// else if (self.weapon == cu_IT_GRENADE_LAUNCHER)
	}
	else if (E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// self.weaponmodel = "progs/v_rock.mdl";
		QSETI(G->self, fld::weaponmodel, 792752, QSTR(54101, "progs/v_rock.mdl"));
		// else if (self.weapon == cu_IT_ROCKET_LAUNCHER)
	}
	else if (E(G->self)->weapon == G->FL_MONSTER_)
	{
		// self.weaponmodel = "progs/v_rock2.mdl";
		QSETI(G->self, fld::weaponmodel, 792758, QSTR(54107, "progs/v_rock2.mdl"));
		// else if (self.weapon == cu_IT_LIGHTNING)
	}
	else if (E(G->self)->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// self.weaponmodel = "progs/v_light.mdl";
		QSETI(G->self, fld::weaponmodel, 792764, QSTR(54112, "progs/v_light.mdl"));
		// else
		// self.weaponmodel = cu_string_null;
	}
	else
	{
		QSETI(G->self, fld::weaponmodel, 792767, G->cu_string_null);
		// cu_W_SetCurrentAmmo();
	}
	qc::cu_W_SetCurrentAmmo();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:394
void cu_W_SelectLastWeapon ()
{
	QCPP_ENTERF(22081, 3);
	// if (self.cu_attack_state)
	if (E(G->self)->cu_attack_state != 0.0f)
	{
		// cu_W_Select(self.cu_attack_state);
		qc::cu_W_Select(E(G->self)->cu_attack_state);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:406
float cu_W_Select (float cu_weap)
{
	QCPP_ENTERF(22082, 2);
	float t0;
	// if (cu_weap)
	if (cu_weap != 0.0f)
	{
		// if (self.weapon == cu_weap) return cu_TRUE;
		if (E(G->self)->weapon == cu_weap)
		{
			return QRET(G->TRUE_);
		}
		// if ((self.items & cu_weap) == 0) return cu_FALSE;
		if ((float)((int)E(G->self)->items & (int)cu_weap) == 0.0f)
		{
			return QRET(0.0f);
		}
		// if (!cu_W_HasAmmo(cu_weap)) return cu_FALSE;
		t0 = qc::cu_W_HasAmmo(cu_weap);
		if (!QI(t0))
		{
			return QRET(0.0f);
		}
		// self.cu_attack_state = self.weapon;
		QSETF(G->self, fld::cu_attack_state, 792794, E(G->self)->weapon);
	}
	// self.weapon = cu_weap;
	QSETF(G->self, fld::weapon, 792796, cu_weap);
	// cu_W_ResetWeaponState();
	qc::cu_W_ResetWeaponState();
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_weapons.qc:431
void cu_W_Attack ()
{
	QCPP_ENTERF(22083, 3);
	float t0, t1;
	// if (self.weapon && !cu_W_HasAmmo(self.weapon))
	t0 = E(G->self)->weapon;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !qc::cu_W_HasAmmo(E(G->self)->weapon);
	}
	if (t0 && t1)
	{
		// cu_W_SelectBestWeapon();
		qc::cu_W_SelectBestWeapon();
		// if (!self.weapon || self.weapon == cu_IT_AXE)
		if (!E(G->self)->weapon || E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
		{
			// sprint (self, "not enough ammo.\n");
			qc::sprint(G->self, QSTR(57017, "not enough ammo.\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO))
	}
	if ((float)((int)E(G->self)->cu_customflags & (int)2112.0f) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// makevectors (self.v_angle);   // calculate forward angle for velocity
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// if (self.weapon == cu_IT_AXE)
	if (E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// cu_player_axe();
		qc::cu_player_axe();
		// cu_W_AxeSwing();
		qc::cu_W_AxeSwing();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_show_hostile = time + 1;
	t1 = QF(QCPP_ADDRESS(G->self, fld::cu_show_hostile, 792834));
	QCPP_STOREP(QI(t1), QI(G->time + 1.0f));
	// if (self.weapon == cu_IT_SHOTGUN)
	if (E(G->self)->weapon == G->TRUE_)
	{
		// cu_player_shot1 ();
		qc::cu_player_shot1();
		// cu_W_FireShotgun ();
		qc::cu_W_FireShotgun();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.weapon == cu_IT_SUPER_SHOTGUN)
	if (E(G->self)->weapon == G->VR_ATT_DAGGER_)
	{
		// cu_player_shot1 ();
		qc::cu_player_shot1();
		// cu_W_FireSuperShotgun ();
		qc::cu_W_FireSuperShotgun();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.weapon == cu_IT_NAILGUN || self.weapon == cu_IT_SUPER_NAILGUN)
	if (E(G->self)->weapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || E(G->self)->weapon == G->FL_CLIENT_)
	{
		// cu_player_nail();
		qc::cu_player_nail();
		// cu_W_FireSpikes ();
		qc::cu_W_FireSpikes();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.weapon == cu_IT_GRENADE_LAUNCHER)
	if (E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// cu_player_rocket1();
		qc::cu_player_rocket1();
		// cu_W_FireGrenade();
		qc::cu_W_FireGrenade();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.weapon == cu_IT_ROCKET_LAUNCHER)
	if (E(G->self)->weapon == G->FL_MONSTER_)
	{
		// cu_player_rocket1();
		qc::cu_player_rocket1();
		// cu_W_FireRocket();
		qc::cu_W_FireRocket();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.weapon == cu_IT_LIGHTNING)
	if (E(G->self)->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// cu_player_light1();
		qc::cu_player_light1();
		// self.cu_attack_finished = time + 0.1;
		QSETF(G->self, fld::cu_attack_finished, 792875, G->time + 0.100000001f);
		// sound (self, cu_CHAN_AUTO, "weapons/lstart.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->cVR_OffHand, QSTR(57012, "weapons/lstart.wav"), 1.0f, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_weapons.qc:498
void cu_W_WeaponFrame ()
{
	QCPP_ENTERF(22084, 3);
	// if (self.impulse)
	if (E(G->self)->impulse != 0.0f)
	{
		// cu_ImpulseCommands();
		qc::cu_ImpulseCommands();
	}
	// if (time < self.cu_attack_finished)
	if (G->time < E(G->self)->cu_attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.button0)
	if (E(G->self)->button0 != 0.0f)
	{
		// cu_SuperDamageSound ();
		qc::cu_SuperDamageSound();
		// cu_W_Attack ();
		qc::cu_W_Attack();
	}
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_W_Precache ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_Precache ();
	QCPP_DONEG();
}
void cu_SuperDamageSound ()
{
	float *const qg = qcvm->globals;
	qc::cu_SuperDamageSound ();
	QCPP_DONEG();
}
void cu_W_RankForWeapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_W_RankForWeapon (F(OFS_PARM0));
}
void cu_W_BetterWeapon ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_BetterWeapon (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_W_HasAmmo ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_W_HasAmmo (F(OFS_PARM0));
}
void cu_W_BestWeapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_W_BestWeapon ();
}
void cu_W_SelectBestWeapon ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_SelectBestWeapon ();
	QCPP_DONEG();
}
void cu_W_SelectBestShotgun ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_SelectBestShotgun ();
	QCPP_DONEG();
}
void cu_W_SelectBestNailgun ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_SelectBestNailgun ();
	QCPP_DONEG();
}
void cu_W_ChangeWeapon ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_ChangeWeapon ();
	QCPP_DONEG();
}
void cu_W_Next ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_W_Next (F(OFS_PARM0));
}
void cu_W_Prev ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_W_Prev (F(OFS_PARM0));
}
void cu_CycleWeaponCommand ()
{
	float *const qg = qcvm->globals;
	qc::cu_CycleWeaponCommand ();
	QCPP_DONEG();
}
void cu_CycleWeaponReverseCommand ()
{
	float *const qg = qcvm->globals;
	qc::cu_CycleWeaponReverseCommand ();
	QCPP_DONEG();
}
void cu_W_SetIdleWeaponFrame ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_SetIdleWeaponFrame ();
	QCPP_DONEG();
}
void cu_W_SetCurrentAmmo ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_SetCurrentAmmo ();
	QCPP_DONEG();
}
void cu_W_ResetWeaponState ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_ResetWeaponState ();
	QCPP_DONEG();
}
void cu_W_SelectLastWeapon ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_SelectLastWeapon ();
	QCPP_DONEG();
}
void cu_W_Select ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_W_Select (F(OFS_PARM0));
}
void cu_W_Attack ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_Attack ();
	QCPP_DONEG();
}
void cu_W_WeaponFrame ()
{
	float *const qg = qcvm->globals;
	qc::cu_W_WeaponFrame ();
	QCPP_DONEG();
}
} // namespace qct
