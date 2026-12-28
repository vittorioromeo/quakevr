// vr_toolgun.cpp -- the game code of QuakeC's vr_toolgun.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/items.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg3.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_toolgun.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Toolgun_Precache = 3564;
constexpr int VR_SpawnLive_Finish = 3565;
constexpr int weapon_toolgun = 3566;
constexpr int VR_Toolgun_SpawnInHolster = 3567;
constexpr int VR_Toolgun_Remove = 3568;
constexpr int VR_PickupObj_Place = 828;
constexpr int SUB_Null = 879;
constexpr int MG3_UpgradeStart = 1925;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_toolgun.qc:11
void VR_Toolgun_Precache ()
{
	QCPP_FN (VR_Toolgun_Precache);
	bi::precache_model (QS ("progs/v_toolgun.mdl"));
	bi::precache_model (QS ("progs/flame.mdl"));
	bi::precache_model (QS ("progs/flame2.mdl"));
	bi::precache_model (QS ("progs/vrtorch.mdl"));
	if (qc::VR_Has (QS ("progs/candle.mdl")) != 0.0f)
	{
		bi::precache_model (QS ("progs/candle.mdl"));
	}
	if (qc::VR_Has (QS ("progs/lantern.mdl")) != 0.0f)
	{
		bi::precache_model (QS ("progs/lantern.mdl"));
	}
	bi::precache_sound (QS ("vr/torch_pull.wav"));
	bi::precache_sound (QS ("vr/torch_out.wav"));
	bi::precache_sound (QS ("vr/torch_light.wav"));
	bi::precache_sound (QS ("vr/torch_hit.wav"));
	// (also fire put out by water: vr_burning.qc VR_Burn_Doused)
	bi::precache_sound (QS ("vr/nail_sizzle1.wav"));
	bi::precache_sound (QS ("vr/nail_sizzle2.wav"));
	bi::precache_sound (QS ("misc/null.wav"));
	bi::precache_model (QS ("maps/b_bh10.bsp"));
	bi::precache_model (QS ("maps/b_bh25.bsp"));
	bi::precache_model (QS ("maps/b_bh100.bsp"));
	bi::precache_model (QS ("maps/b_shell0.bsp"));
	bi::precache_model (QS ("maps/b_shell1.bsp"));
	bi::precache_model (QS ("maps/b_nail0.bsp"));
	bi::precache_model (QS ("maps/b_nail1.bsp"));
	bi::precache_model (QS ("maps/b_rock0.bsp"));
	bi::precache_model (QS ("maps/b_rock1.bsp"));
	bi::precache_model (QS ("maps/b_batt0.bsp"));
	bi::precache_model (QS ("maps/b_batt1.bsp"));
	bi::precache_model (QS ("maps/b_explob.bsp"));
	bi::precache_model (QS ("maps/b_exbox2.bsp"));
	if (qc::VR_Has (QS ("maps/b_lnail0.bsp")) != 0.0f)
	{
		bi::precache_model (QS ("maps/b_lnail0.bsp"));
	}
	if (qc::VR_Has (QS ("maps/b_lnail1.bsp")) != 0.0f)
	{
		bi::precache_model (QS ("maps/b_lnail1.bsp"));
	}
	if (qc::VR_Has (QS ("maps/b_mrock0.bsp")) != 0.0f)
	{
		bi::precache_model (QS ("maps/b_mrock0.bsp"));
	}
	if (qc::VR_Has (QS ("maps/b_mrock1.bsp")) != 0.0f)
	{
		bi::precache_model (QS ("maps/b_mrock1.bsp"));
	}
	if (qc::VR_Has (QS ("maps/b_plas0.bsp")) != 0.0f)
	{
		bi::precache_model (QS ("maps/b_plas0.bsp"));
	}
	if (qc::VR_Has (QS ("maps/b_plas1.bsp")) != 0.0f)
	{
		bi::precache_model (QS ("maps/b_plas1.bsp"));
	}
	if (qc::VR_Has (QS ("maps/ad_brk/rock01.bsp")) != 0.0f)
	{
		bi::precache_model (QS ("maps/ad_brk/rock01.bsp"));
	}
	if (qc::VR_Has (QS ("maps/ad_brk/rock02.bsp")) != 0.0f)
	{
		bi::precache_model (QS ("maps/ad_brk/rock02.bsp"));
	}
}

// vr_toolgun.qc:66
void VR_SpawnLive_Finish ()
{
	QCPP_FN (VR_SpawnLive_Finish);
	if (E (G->self)->think == game::Fn (fnum::MG3_UpgradeStart))
	{
		qc::MG3_UpgradeStart (game::self ());
	}
	// (AD's items: their delayed start)
	qc::AD_SpawnLive_Finish ();
	if (QCPP_SNOT (E (G->self)->classname))
	{
		// (removed by its start: an empty backpack, one stuck in a wall)
		return;
	}
	if (!QI (qc::VRPlaceItemNow ()))
	{
		// (fell out of the level: removed)
		return;
	}
	if (E (G->self)->think2 == game::Fn (fnum::VR_PickupObj_Place))
	{
		qc::VR_PickupObj_Place (game::self ());
		if (E (G->self)->think2 == game::Fn (fnum::VR_PickupObj_Place))
		{
			game::self ().set (&qfields::think2, game::Fn (fnum::SUB_Null));
			game::self ().set (&qfields::nextthink2, 0.0f);
		}
	}
}

/*QUAKED weapon_toolgun (0 .5 .8) (-16 -16 0) (16 16 32)
The toolgun lying ready to be picked up (Quake VR): a debug and sandbox tool (docs/vr-port/TOOLGUN.md). It falls from its
origin and settles on the floor. "angle" or "angles": how it lies (none: any way).
*/
// vr_toolgun.qc:96
void weapon_toolgun ()
{
	QCPP_FN (weapon_toolgun);
	const Ent self = game::self ();
	glm::vec3 a = self->angles;
	if (qveq (a, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		a = qc::randomVec (180.0f);
	}
	// CreateThrownWeapon(self, WID_TOOLGUN, 0 /* weaponflags ./, WeaponInst_New(0),
	// WeaponIdToThrowDamage(WID_TOOLGUN));
	float t0 = qc::WeaponInst_New (0.0f).bits ();
	float t90 = qc::WeaponIdToThrowDamage (19.0f);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t90;
	QCALL (qc::CreateThrownWeapon,
	       G->self,
	       19.0f,
	       0.0f,
	       t0,
	       self->origin,
	       a,
	       glm::vec3 (0.0f, 0.0f, 0.0f),
	       glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::remove (G->self);
}

// vr_toolgun.qc:114
void VR_Toolgun_SpawnInHolster (Ent self)
{
	QCPP_FN (VR_Toolgun_SpawnInHolster);
	// if(!cvar_hget(cvarh_vr_debug_spawn_toolgun))
	if (!qbi::cvar_hget (G->cvarh_vr_debug_spawn_toolgun))
	{
		return;
	}
	if ((self->weapon == WID_TOOLGUN) || (self->weapon2 == WID_TOOLGUN))
	{
		return;
	}
	float order0 = qk::QVR_HS_RIGHT_HIP_HOLSTER;
	float order1 = qk::QVR_HS_LEFT_HIP_HOLSTER;
	float order2 = qk::QVR_HS_RIGHT_UPPER_HOLSTER;
	float order3 = qk::QVR_HS_LEFT_UPPER_HOLSTER;
	float order4 = qk::QVR_HS_RIGHT_SHOULDER_HOLSTER;
	float order5 = qk::QVR_HS_LEFT_SHOULDER_HOLSTER;
	float empty = -1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < 6.0f))
	{
		float hs = i == 0.0f
		               ? order0
		               : (i == 1.0f ? order1 : (i == 2.0f ? order2 : (i == 3.0f ? order3 : (i == 4.0f ? order4 : order5))));
		float w = qc::getHolsterWeapon (self, hs);
		if (w == WID_TOOLGUN)
		{
			// (carried already)
			return;
		}
		if ((w == WID_FIST) && (empty < 0.0f))
		{
			empty = hs;
		}
		i = i + 1.0f;
	}
	if (empty < 0.0f)
	{
		bi::dprint (QS ("toolgun: every holster taken: none put in one\n"));
		return;
	}
	qc::setHolsterWeapon (self, empty, WID_TOOLGUN);
	// setHolsterWeaponModel(empty, WeaponIdToModel(WID_TOOLGUN, 0));
	qc::setHolsterWeaponModel (self, empty, game::Str (QI (qc::WeaponIdToModel (19.0f, 0.0f).bits ())));
	qc::setHolsterWeaponFlags (self, empty, 0.0f);
	qc::VRSetEntHolsterWeaponInst (self, empty, qc::WeaponInst_New (0.0f));
	bi::dprint (bi::sprintf (QS ("toolgun: put in holster %g (vr_debug_spawn_toolgun)\n"), empty));
}

// vr_toolgun.qc:156
void VR_Toolgun_Remove (Ent e)
{
	QCPP_FN (VR_Toolgun_Remove);
	if (e == G->world || (float)((int)E (e)->flags & (int)qk::FL_CLIENT))
	{
		return;
	}
	qc::VR_Scene_Remove (e);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
