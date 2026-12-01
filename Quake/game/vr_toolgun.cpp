// vr_toolgun.cpp -- the game code of QuakeC's vr_toolgun.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/items.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg3.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_toolgun.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Toolgun_Precache = 3564;
constexpr int VR_SpawnLive_Finish = 3565;
constexpr int weapon_toolgun = 3566;
constexpr int VR_Toolgun_SpawnInHolster = 3567;
constexpr int VR_Toolgun_Remove = 3568;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm maps_ad_brk_rock01_bsp {58133}; // "maps/ad_brk/rock01.bsp"
constexpr game::StrImm maps_ad_brk_rock02_bsp {58134}; // "maps/ad_brk/rock02.bsp"
constexpr game::StrImm maps_b_batt0_bsp {53963}; // "maps/b_batt0.bsp"
constexpr game::StrImm maps_b_batt1_bsp {53962}; // "maps/b_batt1.bsp"
constexpr game::StrImm maps_b_bh100_bsp {53888}; // "maps/b_bh100.bsp"
constexpr game::StrImm maps_b_bh10_bsp {53883}; // "maps/b_bh10.bsp"
constexpr game::StrImm maps_b_bh25_bsp {53893}; // "maps/b_bh25.bsp"
constexpr game::StrImm maps_b_exbox2_bsp {56728}; // "maps/b_exbox2.bsp"
constexpr game::StrImm maps_b_explob_bsp {56726}; // "maps/b_explob.bsp"
constexpr game::StrImm maps_b_lnail0_bsp {53956}; // "maps/b_lnail0.bsp"
constexpr game::StrImm maps_b_lnail1_bsp {53957}; // "maps/b_lnail1.bsp"
constexpr game::StrImm maps_b_mrock0_bsp {53961}; // "maps/b_mrock0.bsp"
constexpr game::StrImm maps_b_mrock1_bsp {53960}; // "maps/b_mrock1.bsp"
constexpr game::StrImm maps_b_nail0_bsp {53954}; // "maps/b_nail0.bsp"
constexpr game::StrImm maps_b_nail1_bsp {53955}; // "maps/b_nail1.bsp"
constexpr game::StrImm maps_b_plas0_bsp {53965}; // "maps/b_plas0.bsp"
constexpr game::StrImm maps_b_plas1_bsp {53964}; // "maps/b_plas1.bsp"
constexpr game::StrImm maps_b_rock0_bsp {53958}; // "maps/b_rock0.bsp"
constexpr game::StrImm maps_b_rock1_bsp {53959}; // "maps/b_rock1.bsp"
constexpr game::StrImm maps_b_shell0_bsp {53949}; // "maps/b_shell0.bsp"
constexpr game::StrImm maps_b_shell1_bsp {53950}; // "maps/b_shell1.bsp"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm progs_candle_mdl {58131}; // "progs/candle.mdl"
constexpr game::StrImm progs_flame2_mdl {55323}; // "progs/flame2.mdl"
constexpr game::StrImm progs_flame_mdl {56719}; // "progs/flame.mdl"
constexpr game::StrImm progs_lantern_mdl {58132}; // "progs/lantern.mdl"
constexpr game::StrImm progs_v_toolgun_mdl {54140}; // "progs/v_toolgun.mdl"
constexpr game::StrImm progs_vrtorch_mdl {55272}; // "progs/vrtorch.mdl"
constexpr game::StrImm toolgun_every_holster_taken_none_put {58135}; // "toolgun: every holster taken: none put in one\n"
constexpr game::StrImm toolgun_put_in_holster_g_vr {58136}; // "toolgun: put in holster %g (vr_debug_spawn_toolgun)\n"
constexpr game::StrImm vr_nail_sizzle1_wav {55324}; // "vr/nail_sizzle1.wav"
constexpr game::StrImm vr_nail_sizzle2_wav {55325}; // "vr/nail_sizzle2.wav"
constexpr game::StrImm vr_torch_hit_wav {55278}; // "vr/torch_hit.wav"
constexpr game::StrImm vr_torch_light_wav {55291}; // "vr/torch_light.wav"
constexpr game::StrImm vr_torch_out_wav {55285}; // "vr/torch_out.wav"
constexpr game::StrImm vr_torch_pull_wav {55273}; // "vr/torch_pull.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_toolgun.qc:11
void VR_Toolgun_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Toolgun_Precache);
	bool t0;
	// precache_model("progs/v_toolgun.mdl");
	bi::precache_model (qstr::progs_v_toolgun_mdl);
	// precache_model("progs/flame.mdl");
	bi::precache_model (qstr::progs_flame_mdl);
	// precache_model("progs/flame2.mdl");
	bi::precache_model (qstr::progs_flame2_mdl);
	// precache_model("progs/vrtorch.mdl");
	bi::precache_model (qstr::progs_vrtorch_mdl);
	// if(VR_Has("progs/candle.mdl")) { precache_model("progs/candle.mdl"); }
	t0 = qc::VR_Has (qstr::progs_candle_mdl) != 0.0f;
	if (t0)
	{
		bi::precache_model (qstr::progs_candle_mdl);
	}
	// if(VR_Has("progs/lantern.mdl")) { precache_model("progs/lantern.mdl"); }
	t0 = qc::VR_Has (qstr::progs_lantern_mdl) != 0.0f;
	if (t0)
	{
		bi::precache_model (qstr::progs_lantern_mdl);
	}
	// precache_sound("vr/torch_pull.wav");
	bi::precache_sound (qstr::vr_torch_pull_wav);
	// precache_sound("vr/torch_out.wav");
	bi::precache_sound (qstr::vr_torch_out_wav);
	// precache_sound("vr/torch_light.wav");
	bi::precache_sound (qstr::vr_torch_light_wav);
	// precache_sound("vr/torch_hit.wav");
	bi::precache_sound (qstr::vr_torch_hit_wav);
	// precache_sound("vr/nail_sizzle1.wav"); // (also fire put out by water: vr_burning.qc VR_Burn_Doused)
	bi::precache_sound (qstr::vr_nail_sizzle1_wav);
	// precache_sound("vr/nail_sizzle2.wav");
	bi::precache_sound (qstr::vr_nail_sizzle2_wav);
	// precache_sound("misc/null.wav");
	bi::precache_sound (qstr::misc_null_wav);
	// precache_model("maps/b_bh10.bsp");
	bi::precache_model (qstr::maps_b_bh10_bsp);
	// precache_model("maps/b_bh25.bsp");
	bi::precache_model (qstr::maps_b_bh25_bsp);
	// precache_model("maps/b_bh100.bsp");
	bi::precache_model (qstr::maps_b_bh100_bsp);
	// precache_model("maps/b_shell0.bsp");
	bi::precache_model (qstr::maps_b_shell0_bsp);
	// precache_model("maps/b_shell1.bsp");
	bi::precache_model (qstr::maps_b_shell1_bsp);
	// precache_model("maps/b_nail0.bsp");
	bi::precache_model (qstr::maps_b_nail0_bsp);
	// precache_model("maps/b_nail1.bsp");
	bi::precache_model (qstr::maps_b_nail1_bsp);
	// precache_model("maps/b_rock0.bsp");
	bi::precache_model (qstr::maps_b_rock0_bsp);
	// precache_model("maps/b_rock1.bsp");
	bi::precache_model (qstr::maps_b_rock1_bsp);
	// precache_model("maps/b_batt0.bsp");
	bi::precache_model (qstr::maps_b_batt0_bsp);
	// precache_model("maps/b_batt1.bsp");
	bi::precache_model (qstr::maps_b_batt1_bsp);
	// precache_model("maps/b_explob.bsp");
	bi::precache_model (qstr::maps_b_explob_bsp);
	// precache_model("maps/b_exbox2.bsp");
	bi::precache_model (qstr::maps_b_exbox2_bsp);
	// if(VR_Has("maps/b_lnail0.bsp")) { precache_model("maps/b_lnail0.bsp"); }
	t0 = qc::VR_Has (qstr::maps_b_lnail0_bsp) != 0.0f;
	if (t0)
	{
		bi::precache_model (qstr::maps_b_lnail0_bsp);
	}
	// if(VR_Has("maps/b_lnail1.bsp")) { precache_model("maps/b_lnail1.bsp"); }
	t0 = qc::VR_Has (qstr::maps_b_lnail1_bsp) != 0.0f;
	if (t0)
	{
		bi::precache_model (qstr::maps_b_lnail1_bsp);
	}
	// if(VR_Has("maps/b_mrock0.bsp")) { precache_model("maps/b_mrock0.bsp"); }
	t0 = qc::VR_Has (qstr::maps_b_mrock0_bsp) != 0.0f;
	if (t0)
	{
		bi::precache_model (qstr::maps_b_mrock0_bsp);
	}
	// if(VR_Has("maps/b_mrock1.bsp")) { precache_model("maps/b_mrock1.bsp"); }
	t0 = qc::VR_Has (qstr::maps_b_mrock1_bsp) != 0.0f;
	if (t0)
	{
		bi::precache_model (qstr::maps_b_mrock1_bsp);
	}
	// if(VR_Has("maps/b_plas0.bsp")) { precache_model("maps/b_plas0.bsp"); }
	t0 = qc::VR_Has (qstr::maps_b_plas0_bsp) != 0.0f;
	if (t0)
	{
		bi::precache_model (qstr::maps_b_plas0_bsp);
	}
	// if(VR_Has("maps/b_plas1.bsp")) { precache_model("maps/b_plas1.bsp"); }
	t0 = qc::VR_Has (qstr::maps_b_plas1_bsp) != 0.0f;
	if (t0)
	{
		bi::precache_model (qstr::maps_b_plas1_bsp);
	}
	// if(VR_Has("maps/ad_brk/rock01.bsp")) { precache_model("maps/ad_brk/rock01.bsp"); }
	t0 = qc::VR_Has (qstr::maps_ad_brk_rock01_bsp) != 0.0f;
	if (t0)
	{
		bi::precache_model (qstr::maps_ad_brk_rock01_bsp);
	}
	// if(VR_Has("maps/ad_brk/rock02.bsp")) { precache_model("maps/ad_brk/rock02.bsp"); }
	t0 = qc::VR_Has (qstr::maps_ad_brk_rock02_bsp) != 0.0f;
	if (t0)
	{
		bi::precache_model (qstr::maps_ad_brk_rock02_bsp);
	}
	// };
}

// vr_toolgun.qc:66
void VR_SpawnLive_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SpawnLive_Finish);
	int t0;
	// if(self.think == MG3_UpgradeStart)
	if (E (G->self)->think == G->MG3_UpgradeStart)
	{
		// MG3_UpgradeStart();
		qc::MG3_UpgradeStart (game::self ());
	}
	// AD_SpawnLive_Finish(); // (AD's items: their delayed start)
	qc::AD_SpawnLive_Finish ();
	// if(!self.classname)
	if (QCPP_SNOT (E (G->self)->classname))
	{
		// return; // (removed by its start: an empty backpack, one stuck in a wall)
		return;
	}
	// if(!VRPlaceItemNow())
	t0 = QI (qc::VRPlaceItemNow ());
	if (!t0)
	{
		// return; // (fell out of the level: removed)
		return;
	}
	// if(self.think2 == VR_PickupObj_Place)
	if (E (G->self)->think2 == G->VR_PickupObj_Place)
	{
		// VR_PickupObj_Place();
		qc::VR_PickupObj_Place (game::self ());
		// if(self.think2 == VR_PickupObj_Place)
		if (E (G->self)->think2 == G->VR_PickupObj_Place)
		{
			// self.think2 = SUB_Null;
			game::self ().set (&qfields::think2, G->SUB_Null);
			// self.nextthink2 = 0;
			game::self ().set (&qfields::nextthink2, 0.0f);
		}
		// };
	}
}

/*QUAKED weapon_toolgun (0 .5 .8) (-16 -16 0) (16 16 32)
The toolgun lying ready to be picked up (Quake VR): a debug and sandbox tool (docs/vr-port/TOOLGUN.md). It falls from its
origin and settles on the floor. "angle" or "angles": how it lies (none: any way).
*/
// vr_toolgun.qc:96
void weapon_toolgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_toolgun);
	const Ent self = game::self ();
	float t0;
	glm::vec3 a;
	// vector a = self.angles;
	a = self->angles;
	// if(a == '0 0 0')
	if (qveq (a, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// a = randomVec(180);
		a = qc::randomVec (180.0f);
	}
	// CreateThrownWeapon(self, WID_TOOLGUN, 0 /* weaponflags ./, WeaponInst_New(0),
	// WeaponIdToThrowDamage(WID_TOOLGUN));
	t0 = qc::WeaponInst_New (0.0f).bits ();
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (19.0f);
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = F (OFS_RETURN);
	QCALL (qc::CreateThrownWeapon,
	       G->self,
	       19.0f,
	       0.0f,
	       t0,
	       self->origin,
	       a,
	       glm::vec3 (0.0f, 0.0f, 0.0f),
	       glm::vec3 (0.0f, 0.0f, 0.0f));
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_toolgun.qc:114
void VR_Toolgun_SpawnInHolster (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Toolgun_SpawnInHolster);
	float t1 = F (82973); // (read before written on a path: the VM's slot)
	float order0, order1, order2, order3, order4, order5, empty, i, hs, ternary, ternary_77509, ternary_77510,
	    ternary_77511, ternary_77512, w, t0;
	// if(!cvar_hget(cvarh_vr_debug_spawn_toolgun) || getWeaponMode() != QVR_WEAPONMODE_IMMERSIVE)
	t0 = !qbi::cvar_hget (G->cvarh_vr_debug_spawn_toolgun);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::getWeaponMode ();
		t1 = F (OFS_RETURN) != G->cVR_OffHand;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(self.weapon == WID_TOOLGUN || self.weapon2 == WID_TOOLGUN)
	t0 = self->weapon == 19.0f;
	if (!QI (t0))
	{
		t1 = self->weapon2 == 19.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float order0 = QVR_HS_RIGHT_HIP_HOLSTER, order1 = QVR_HS_LEFT_HIP_HOLSTER, order2 = QVR_HS_RIGHT_UPPER_HOLSTER;
	order0 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	order1 = G->AID_LAVA_NAILS_;
	order2 = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	// float order3 = QVR_HS_LEFT_UPPER_HOLSTER, order4 = QVR_HS_RIGHT_SHOULDER_HOLSTER, order5 = QVR_HS_LEFT_SHOULDER_HOLSTER;
	order3 = G->FL_CLIENT_;
	order4 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	order5 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// float empty = -1;
	empty = -1.0f;
	// for(float i = 0; i < 6; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 6.0f))
			break;
		// float hs = i == 0 ? order0 : (i == 1 ? order1 : (i == 2 ? order2 : (i == 3 ? order3 : (i == 4 ? order4 : order5))));
		if (i == 0.0f)
		{
			ternary = order0;
		}
		else
		{
			if (i == 1.0f)
			{
				ternary_77509 = order1;
			}
			else
			{
				if (i == 2.0f)
				{
					ternary_77510 = order2;
				}
				else
				{
					if (i == 3.0f)
					{
						ternary_77511 = order3;
					}
					else
					{
						if (i == 4.0f)
						{
							ternary_77512 = order4;
						}
						else
						{
							ternary_77512 = order5;
						}
						ternary_77511 = ternary_77512;
					}
					ternary_77510 = ternary_77511;
				}
				ternary_77509 = ternary_77510;
			}
			ternary = ternary_77509;
		}
		hs = ternary;
		// float w = getHolsterWeapon(hs);
		w = qc::getHolsterWeapon (self, hs);
		// if(w == WID_TOOLGUN)
		if (w == 19.0f)
		{
			// return; // (carried already)
			return;
		}
		// if(w == WID_FIST && empty < 0)
		if ((w == 0.0f) && (empty < 0.0f))
		{
			// empty = hs;
			empty = hs;
		}
		// }
		i = i + 1.0f;
	}
	// if(empty < 0)
	if (empty < 0.0f)
	{
		// dprint("toolgun: every holster taken: none put in one\n");
		bi::dprint (qstr::toolgun_every_holster_taken_none_put);
		// return;
		return;
	}
	// setHolsterWeapon(empty, WID_TOOLGUN);
	qc::setHolsterWeapon (self, empty, 19.0f);
	// setHolsterWeaponModel(empty, WeaponIdToModel(WID_TOOLGUN, 0));
	qc::setHolsterWeaponModel (self, empty, game::Str (QI (qc::WeaponIdToModel (19.0f, 0.0f).bits ())));
	// setHolsterWeaponFlags(empty, 0);
	qc::setHolsterWeaponFlags (self, empty, 0.0f);
	// VRSetEntHolsterWeaponInst(self, empty, WeaponInst_New(0));
	I (OFS_RETURN) = qc::WeaponInst_New (0.0f).ofs ();
	qc::VRSetEntHolsterWeaponInst (self, empty, Ent (QI (F (OFS_RETURN))));
	// dprint(sprintf("toolgun: put in holster %g (vr_debug_spawn_toolgun)\n", empty));
	bi::dprint (bi::sprintf (qstr::toolgun_put_in_holster_g_vr, empty));
	// };
}

// vr_toolgun.qc:156
void VR_Toolgun_Remove (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Toolgun_Remove);
	// if(e == world || (e.flags & FL_CLIENT))
	if (e == G->world || (float)((int)E (e)->flags & (int)G->FL_CLIENT_))
	{
		// return;
		return;
	}
	// VR_Scene_Remove(e);
	qc::VR_Scene_Remove (e);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Toolgun_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_Toolgun_Precache ();
	QCPP_DONEG ();
}
void VR_SpawnLive_Finish ()
{
	float* const qg = qcvm->globals;
	qc::VR_SpawnLive_Finish ();
	QCPP_DONEG ();
}
void weapon_toolgun ()
{
	float* const qg = qcvm->globals;
	qc::weapon_toolgun ();
	QCPP_DONEG ();
}
void VR_Toolgun_SpawnInHolster ()
{
	float* const qg = qcvm->globals;
	qc::VR_Toolgun_SpawnInHolster (game::self ());
	QCPP_DONEG ();
}
void VR_Toolgun_Remove ()
{
	float* const qg = qcvm->globals;
	qc::VR_Toolgun_Remove (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
