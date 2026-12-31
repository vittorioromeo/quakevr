// cu_weapons.cpp -- the game code of QuakeC's copper/cu_weapons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/vr.h"
#include "gview/copper/cu_weapons.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_weapons.qc:18
void cu_W_Precache ()
{
	QCPP_FN (cu_W_Precache);
	bi::precache_sound (QS ("weapons/r_exp3.wav"));
	// nailgun
	bi::precache_sound (QS ("weapons/rocket1i.wav"));
	bi::precache_sound (QS ("weapons/sgun1.wav"));
	// sg
	bi::precache_sound (QS ("weapons/guncock.wav"));
	// ricochet (used in c code)
	bi::precache_sound (QS ("weapons/ric1.wav"));
	// ricochet (used in c code)
	bi::precache_sound (QS ("weapons/ric2.wav"));
	// ricochet (used in c code)
	bi::precache_sound (QS ("weapons/ric3.wav"));
	// super spikes
	bi::precache_sound (QS ("weapons/spike2.wav"));
	// spikes tink (used in c code)
	bi::precache_sound (QS ("weapons/tink1.wav"));
	// grenade launcher
	bi::precache_sound (QS ("weapons/grenade.wav"));
	// grenade bounce
	bi::precache_sound (QS ("weapons/bounce.wav"));
	// ssg
	bi::precache_sound (QS ("weapons/shotgn2.wav"));
	bi::precache_model2 (QS ("progs/k_spike.mdl"));
	bi::precache_model (QS ("progs/lavaball.mdl"));
	// lightning
	bi::precache_sound (QS ("weapons/lhit.wav"));
	// lightning start
	bi::precache_sound (QS ("weapons/lstart.wav"));
	// ax swoosh
	bi::precache_sound (QS ("weapons/ax1.wav"));
	// ax hit meat
	bi::precache_sound2 (QS ("weapons/axhit1.wav"));
	// ax hit meat 2
	bi::precache_sound2 (QS ("weapons/axhit2.wav"));
	// ax hit me
	bi::precache_sound (QS ("player/axhit1.wav"));
	// ax hit world
	bi::precache_sound (QS ("player/axhit2.wav"));
	bi::precache_sound (QS ("zombie/z_hit.wav"));
	bi::precache_model (game::Str (QI (qc::VR_ModelOr (QS ("progs/v_axe2.mdl"), QS ("progs/v_axe.mdl")).bits ())));
	bi::precache_model (QS ("progs/v_shot.mdl"));
	bi::precache_model (QS ("progs/v_nail.mdl"));
	bi::precache_model (QS ("progs/v_rock.mdl"));
	bi::precache_model (QS ("progs/v_shot2.mdl"));
	bi::precache_model (QS ("progs/v_nail2.mdl"));
	bi::precache_model (QS ("progs/v_rock2.mdl"));
	bi::precache_model (QS ("progs/v_light.mdl"));
}

// copper/cu_weapons.qc:80
float cu_W_RankForWeapon (float cu_w)
{
	QCPP_FN (cu_W_RankForWeapon);
	if (!QI (cu_w))
	{
		return 666.0f;
	}
	if (cu_w == qk::IT_LIGHTNING)
	{
		return 1.0f;
	}
	if (cu_w == qk::IT_ROCKET_LAUNCHER)
	{
		return 2.0f;
	}
	if (cu_w == qk::IT_SUPER_NAILGUN)
	{
		return 3.0f;
	}
	if (cu_w == qk::IT_GRENADE_LAUNCHER)
	{
		return 4.0f;
	}
	if (cu_w == qk::IT_SUPER_SHOTGUN)
	{
		return 5.0f;
	}
	if (cu_w == qk::IT_NAILGUN)
	{
		return 6.0f;
	}
	return 7.0f;
}

// copper/cu_weapons.qc:106
void cu_W_BetterWeapon (Ent cu_e, float cu_new)
{
	QCPP_FN (cu_W_BetterWeapon);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float t0;
	int cu_oself = G->self.ofs ();
	if (!QI (G->deathmatch))
	{
		t0 = qc::cu_has_quad (cu_e);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::cu_has_invis (cu_e);
		}
		if ((t0 || F (OFS_RETURN)) && ((cu_new == qk::IT_ROCKET_LAUNCHER) || (cu_new == qk::IT_GRENADE_LAUNCHER)))
		{
			return;
		}
		t1 = cu_new == qk::IT_LIGHTNING;
		if ((E (cu_e)->waterlevel >= 2.0f) && t1)
		{
			return;
		}
	}
	G->self = cu_e;
	t0 = !G->deathmatch;
	if (!QI (t0))
	{
		t1 = qc::cu_W_RankForWeapon (cu_new);
		t1 = t1 < qc::cu_W_RankForWeapon (E (G->self)->weapon);
	}
	if (t0 || t1)
	{
		qc::cu_W_Select (game::self (), cu_new);
	}
	G->self = Ent (cu_oself);
}

// copper/cu_weapons.qc:126
float cu_W_HasAmmo (Ent self, float cu_weap)
{
	QCPP_FN (cu_W_HasAmmo);
	if ((!cu_weap) || (cu_weap == qk::IT_AXE))
	{
		return 1.0f;
	}
	if (cu_weap == qk::IT_SUPER_SHOTGUN)
	{
		return self->ammo_shells >= 2.0f;
	}
	if (cu_weap == qk::IT_SHOTGUN)
	{
		return self->ammo_shells >= 1.0f;
	}
	if (cu_weap == qk::IT_NAILGUN)
	{
		return self->ammo_nails >= 1.0f;
	}
	if (cu_weap == qk::IT_SUPER_NAILGUN)
	{
		return self->ammo_nails >= 2.0f;
	}
	if (cu_weap == qk::IT_LIGHTNING)
	{
		return self->ammo_cells >= 1.0f;
	}
	if ((cu_weap == qk::IT_GRENADE_LAUNCHER) || (cu_weap == qk::IT_ROCKET_LAUNCHER))
	{
		return self->ammo_rockets >= 1.0f;
	}
	return 0.0f;
}

// copper/cu_weapons.qc:141
float cu_W_BestWeapon (Ent self)
{
	QCPP_FN (cu_W_BestWeapon);
	float t0 = (float)((int)self->items & (int)qk::IT_SUPER_NAILGUN);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::cu_W_HasAmmo (self, qk::IT_SUPER_NAILGUN);
	}
	if (t0 && F (OFS_RETURN))
	{
		return qk::IT_SUPER_NAILGUN;
	}
	t0 = (float)((int)self->items & (int)qk::IT_SUPER_SHOTGUN);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::cu_W_HasAmmo (self, qk::IT_SUPER_SHOTGUN);
	}
	if (t0 && F (OFS_RETURN))
	{
		return qk::IT_SUPER_SHOTGUN;
	}
	if (((float)((int)self->items & (int)qk::IT_LIGHTNING) && (self->waterlevel <= 1.0f)) &&
	    qc::cu_W_HasAmmo (self, qk::IT_LIGHTNING))
	{
		return qk::IT_LIGHTNING;
	}
	t0 = (float)((int)self->items & (int)qk::IT_NAILGUN);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::cu_W_HasAmmo (self, qk::IT_NAILGUN);
	}
	if (t0 && F (OFS_RETURN))
	{
		return qk::IT_NAILGUN;
	}
	t0 = (float)((int)self->items & (int)qk::IT_SHOTGUN);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::cu_W_HasAmmo (self, qk::IT_SHOTGUN);
	}
	if (t0 && F (OFS_RETURN))
	{
		return qk::IT_SHOTGUN;
	}
	if ((float)((int)self->items & (int)qk::IT_AXE) != 0.0f)
	{
		return qk::IT_AXE;
	}
	t0 = (float)((int)self->items & (int)qk::IT_ROCKET_LAUNCHER);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::cu_W_HasAmmo (self, qk::IT_ROCKET_LAUNCHER);
	}
	if (t0 && F (OFS_RETURN))
	{
		return qk::IT_ROCKET_LAUNCHER;
	}
	t0 = (float)((int)self->items & (int)qk::IT_GRENADE_LAUNCHER);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::cu_W_HasAmmo (self, qk::IT_GRENADE_LAUNCHER);
	}
	if (t0 && F (OFS_RETURN))
	{
		return qk::IT_GRENADE_LAUNCHER;
	}
	return 0.0f;
}

// copper/cu_weapons.qc:165
void cu_W_SelectBestWeapon (Ent self)
{
	QCPP_FN (cu_W_SelectBestWeapon);
	qc::cu_W_Select (self, qc::cu_W_BestWeapon (self));
}

// copper/cu_weapons.qc:329
void cu_W_SetIdleWeaponFrame (Ent self)
{
	const FnFrame frame (fnum::cu_W_SetIdleWeaponFrame);
	self.set (&qfields::weaponframe, 0.0f);
}

// copper/cu_weapons.qc:334
void cu_W_SetCurrentAmmo (Ent self)
{
	QCPP_FN (cu_W_SetCurrentAmmo);
	// self.items = self.items - ( self.items & (cu_IT_SHELLS | cu_IT_NAILS | cu_IT_ROCKETS | cu_IT_CELLS) );
	QSETF (self, fld::items, 792664, self->items - (float)((int)self->items & (int)3840.0f));
	if (self->weapon == qk::IT_SHOTGUN || self->weapon == qk::IT_SUPER_SHOTGUN)
	{
		self.set (&qfields::currentammo, self->ammo_shells);
		self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_SHELLS));
		return;
	}
	if (self->weapon == qk::IT_NAILGUN || self->weapon == qk::IT_SUPER_NAILGUN)
	{
		self.set (&qfields::currentammo, self->ammo_nails);
		self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_NAILS));
		return;
	}
	if (self->weapon == qk::IT_GRENADE_LAUNCHER || self->weapon == qk::IT_ROCKET_LAUNCHER)
	{
		self.set (&qfields::currentammo, self->ammo_rockets);
		self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_ROCKETS));
		return;
	}
	if (self->weapon == qk::IT_LIGHTNING)
	{
		self.set (&qfields::currentammo, self->ammo_cells);
		self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_CELLS));
		return;
	}
	self.set (&qfields::currentammo, 0.0f);
}

// copper/cu_weapons.qc:364
void cu_W_ResetWeaponState (Ent self)
{
	QCPP_FN (cu_W_ResetWeaponState);
	// get out of any weapon firing states
	game::playFrame (game::Fn (fnum::cu_player_run), self);
	// reset nailgun barrel cycle
	self.set (&qfields::lip, 0.0f);
	self.set (&qfields::weaponframe, 0.0f);
	if (self->weapon == qk::IT_AXE)
	{
		self.set (&qfields::weaponmodel, qc::VR_ModelOr (QS ("progs/v_axe2.mdl"), QS ("progs/v_axe.mdl")));
	}
	else if (self->weapon == qk::IT_SHOTGUN)
	{
		self.set (&qfields::weaponmodel, QS ("progs/v_shot.mdl"));
	}
	else if (self->weapon == qk::IT_SUPER_SHOTGUN)
	{
		self.set (&qfields::weaponmodel, QS ("progs/v_shot2.mdl"));
	}
	else if (self->weapon == qk::IT_NAILGUN)
	{
		self.set (&qfields::weaponmodel, QS ("progs/v_nail.mdl"));
	}
	else if (self->weapon == qk::IT_SUPER_NAILGUN)
	{
		self.set (&qfields::weaponmodel, QS ("progs/v_nail2.mdl"));
	}
	else if (self->weapon == qk::IT_GRENADE_LAUNCHER)
	{
		self.set (&qfields::weaponmodel, QS ("progs/v_rock.mdl"));
	}
	else if (self->weapon == qk::IT_ROCKET_LAUNCHER)
	{
		self.set (&qfields::weaponmodel, QS ("progs/v_rock2.mdl"));
	}
	else if (self->weapon == qk::IT_LIGHTNING)
	{
		self.set (&qfields::weaponmodel, QS ("progs/v_light.mdl"));
	}
	else
	{
		self.set (&qfields::weaponmodel, game::Str {});
	}
	qc::cu_W_SetCurrentAmmo (self);
}

// copper/cu_weapons.qc:406
float cu_W_Select (Ent self, float cu_weap)
{
	QCPP_FN (cu_W_Select);
	if (cu_weap != 0.0f)
	{
		if (self->weapon == cu_weap)
		{
			return 1.0f;
		}
		if ((float)((int)self->items & (int)cu_weap) == 0.0f)
		{
			return 0.0f;
		}
		if (!QI (qc::cu_W_HasAmmo (self, cu_weap)))
		{
			return 0.0f;
		}
		self.set (&qfields::cu_attack_state, self->weapon);
	}
	self.set (&qfields::weapon, cu_weap);
	qc::cu_W_ResetWeaponState (self);
	return 1.0f;
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
