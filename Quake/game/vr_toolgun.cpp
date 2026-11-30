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
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int remove = 14;
constexpr int dprint = 22;
constexpr int sprintf = 65;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_toolgun.qc:11
void VR_Toolgun_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Toolgun_Precache, 2);
	bool t0;
	// precache_model("progs/v_toolgun.mdl");
	QBUILTIN(qb::precache_model, QSTR(54140, "progs/v_toolgun.mdl"));
	// precache_model("progs/flame.mdl");
	QBUILTIN(qb::precache_model, QSTR(56719, "progs/flame.mdl"));
	// precache_model("progs/flame2.mdl");
	QBUILTIN(qb::precache_model, QSTR(55323, "progs/flame2.mdl"));
	// precache_model("progs/vrtorch.mdl");
	QBUILTIN(qb::precache_model, QSTR(55272, "progs/vrtorch.mdl"));
	// if(VR_Has("progs/candle.mdl")) { precache_model("progs/candle.mdl"); }
	t0 = qc::VR_Has(QSTR(58131, "progs/candle.mdl")) != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::precache_model, QSTR(58131, "progs/candle.mdl"));
	}
	// if(VR_Has("progs/lantern.mdl")) { precache_model("progs/lantern.mdl"); }
	t0 = qc::VR_Has(QSTR(58132, "progs/lantern.mdl")) != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::precache_model, QSTR(58132, "progs/lantern.mdl"));
	}
	// precache_sound("vr/torch_pull.wav");
	QBUILTIN(qb::precache_sound, QSTR(55273, "vr/torch_pull.wav"));
	// precache_sound("vr/torch_out.wav");
	QBUILTIN(qb::precache_sound, QSTR(55285, "vr/torch_out.wav"));
	// precache_sound("vr/torch_light.wav");
	QBUILTIN(qb::precache_sound, QSTR(55291, "vr/torch_light.wav"));
	// precache_sound("vr/torch_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55278, "vr/torch_hit.wav"));
	// precache_sound("vr/nail_sizzle1.wav"); // (also fire put out by water: vr_burning.qc VR_Burn_Doused)
	QBUILTIN(qb::precache_sound, QSTR(55324, "vr/nail_sizzle1.wav"));
	// precache_sound("vr/nail_sizzle2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55325, "vr/nail_sizzle2.wav"));
	// precache_sound("misc/null.wav");
	QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
	// precache_model("maps/b_bh10.bsp");
	QBUILTIN(qb::precache_model, QSTR(53883, "maps/b_bh10.bsp"));
	// precache_model("maps/b_bh25.bsp");
	QBUILTIN(qb::precache_model, QSTR(53893, "maps/b_bh25.bsp"));
	// precache_model("maps/b_bh100.bsp");
	QBUILTIN(qb::precache_model, QSTR(53888, "maps/b_bh100.bsp"));
	// precache_model("maps/b_shell0.bsp");
	QBUILTIN(qb::precache_model, QSTR(53949, "maps/b_shell0.bsp"));
	// precache_model("maps/b_shell1.bsp");
	QBUILTIN(qb::precache_model, QSTR(53950, "maps/b_shell1.bsp"));
	// precache_model("maps/b_nail0.bsp");
	QBUILTIN(qb::precache_model, QSTR(53954, "maps/b_nail0.bsp"));
	// precache_model("maps/b_nail1.bsp");
	QBUILTIN(qb::precache_model, QSTR(53955, "maps/b_nail1.bsp"));
	// precache_model("maps/b_rock0.bsp");
	QBUILTIN(qb::precache_model, QSTR(53958, "maps/b_rock0.bsp"));
	// precache_model("maps/b_rock1.bsp");
	QBUILTIN(qb::precache_model, QSTR(53959, "maps/b_rock1.bsp"));
	// precache_model("maps/b_batt0.bsp");
	QBUILTIN(qb::precache_model, QSTR(53963, "maps/b_batt0.bsp"));
	// precache_model("maps/b_batt1.bsp");
	QBUILTIN(qb::precache_model, QSTR(53962, "maps/b_batt1.bsp"));
	// precache_model("maps/b_explob.bsp");
	QBUILTIN(qb::precache_model, QSTR(56726, "maps/b_explob.bsp"));
	// precache_model("maps/b_exbox2.bsp");
	QBUILTIN(qb::precache_model, QSTR(56728, "maps/b_exbox2.bsp"));
	// if(VR_Has("maps/b_lnail0.bsp")) { precache_model("maps/b_lnail0.bsp"); }
	t0 = qc::VR_Has(QSTR(53956, "maps/b_lnail0.bsp")) != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::precache_model, QSTR(53956, "maps/b_lnail0.bsp"));
	}
	// if(VR_Has("maps/b_lnail1.bsp")) { precache_model("maps/b_lnail1.bsp"); }
	t0 = qc::VR_Has(QSTR(53957, "maps/b_lnail1.bsp")) != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::precache_model, QSTR(53957, "maps/b_lnail1.bsp"));
	}
	// if(VR_Has("maps/b_mrock0.bsp")) { precache_model("maps/b_mrock0.bsp"); }
	t0 = qc::VR_Has(QSTR(53961, "maps/b_mrock0.bsp")) != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::precache_model, QSTR(53961, "maps/b_mrock0.bsp"));
	}
	// if(VR_Has("maps/b_mrock1.bsp")) { precache_model("maps/b_mrock1.bsp"); }
	t0 = qc::VR_Has(QSTR(53960, "maps/b_mrock1.bsp")) != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::precache_model, QSTR(53960, "maps/b_mrock1.bsp"));
	}
	// if(VR_Has("maps/b_plas0.bsp")) { precache_model("maps/b_plas0.bsp"); }
	t0 = qc::VR_Has(QSTR(53965, "maps/b_plas0.bsp")) != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::precache_model, QSTR(53965, "maps/b_plas0.bsp"));
	}
	// if(VR_Has("maps/b_plas1.bsp")) { precache_model("maps/b_plas1.bsp"); }
	t0 = qc::VR_Has(QSTR(53964, "maps/b_plas1.bsp")) != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::precache_model, QSTR(53964, "maps/b_plas1.bsp"));
	}
	// if(VR_Has("maps/ad_brk/rock01.bsp")) { precache_model("maps/ad_brk/rock01.bsp"); }
	t0 = qc::VR_Has(QSTR(58133, "maps/ad_brk/rock01.bsp")) != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::precache_model, QSTR(58133, "maps/ad_brk/rock01.bsp"));
	}
	// if(VR_Has("maps/ad_brk/rock02.bsp")) { precache_model("maps/ad_brk/rock02.bsp"); }
	t0 = qc::VR_Has(QSTR(58134, "maps/ad_brk/rock02.bsp")) != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::precache_model, QSTR(58134, "maps/ad_brk/rock02.bsp"));
	}
	// };
}

// vr_toolgun.qc:66
void VR_SpawnLive_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SpawnLive_Finish, 3);
	int t0;
	// if(self.think == MG3_UpgradeStart)
	if (E(G->self)->think == G->MG3_UpgradeStart)
	{
		// MG3_UpgradeStart();
		qc::MG3_UpgradeStart();
	}
	// AD_SpawnLive_Finish(); // (AD's items: their delayed start)
	qc::AD_SpawnLive_Finish();
	// if(!self.classname)
	if (QCPP_SNOT(E(G->self)->classname))
	{
		// return; // (removed by its start: an empty backpack, one stuck in a wall)
		return;
	}
	// if(!VRPlaceItemNow())
	t0 = QI(qc::VRPlaceItemNow());
	if (!t0)
	{
		// return; // (fell out of the level: removed)
		return;
	}
	// if(self.think2 == VR_PickupObj_Place)
	if (E(G->self)->think2 == G->VR_PickupObj_Place)
	{
		// VR_PickupObj_Place();
		qc::VR_PickupObj_Place();
		// if(self.think2 == VR_PickupObj_Place)
		if (E(G->self)->think2 == G->VR_PickupObj_Place)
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
	const FnFrame frame (fnum::weapon_toolgun, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 a;
	// vector a = self.angles;
	a = self->angles;
	// if(a == '0 0 0')
	if (qveq(a, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// a = randomVec(180);
		a = qc::randomVec(180.0f);
	}
	// CreateThrownWeapon(self, WID_TOOLGUN, 0 /* weaponflags ./, WeaponInst_New(0),
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	// WeaponIdToThrowDamage(WID_TOOLGUN));
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(19.0f);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = F(OFS_RETURN);
	QCALL(qc::CreateThrownWeapon, G->self, 19.0f, 0.0f, t0, self->origin, a, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_toolgun.qc:114
void VR_Toolgun_SpawnInHolster ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Toolgun_SpawnInHolster, 2);
	const Ent self = game::self ();
	float t1 = F(82973); // (read before written on a path: the VM's slot)
	float order0, order1, order2, order3, order4, order5, empty, i, hs, ternary, ternary_77509, ternary_77510, ternary_77511, ternary_77512, w, t0;
	// if(!cvar_hget(cvarh_vr_debug_spawn_toolgun) || getWeaponMode() != QVR_WEAPONMODE_IMMERSIVE)
	t0 = !qbi::cvar_hget(G->cvarh_vr_debug_spawn_toolgun);
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::getWeaponMode();
		t1 = F(OFS_RETURN) != G->cVR_OffHand;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(self.weapon == WID_TOOLGUN || self.weapon2 == WID_TOOLGUN)
	t0 = self->weapon == 19.0f;
	if (!QI(t0))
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
		frame.loop (2);
		if (!(i < 6.0f)) break;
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
		w = qc::getHolsterWeapon(hs);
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
		QBUILTIN(qb::dprint, QSTR(58135, "toolgun: every holster taken: none put in one\n"));
		// return;
		return;
	}
	// setHolsterWeapon(empty, WID_TOOLGUN);
	qc::setHolsterWeapon(empty, 19.0f);
	// setHolsterWeaponModel(empty, WeaponIdToModel(WID_TOOLGUN, 0));
	I(OFS_RETURN) = qc::WeaponIdToModel(19.0f, 0.0f);
	qc::setHolsterWeaponModel(empty, QI(F(OFS_RETURN)));
	// setHolsterWeaponFlags(empty, 0);
	qc::setHolsterWeaponFlags(empty, 0.0f);
	// VRSetEntHolsterWeaponInst(self, empty, WeaponInst_New(0));
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	qc::VRSetEntHolsterWeaponInst(G->self.ofs (), empty, QI(F(OFS_RETURN)));
	// dprint(sprintf("toolgun: put in holster %g (vr_debug_spawn_toolgun)\n", empty));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58136, "toolgun: put in holster %g (vr_debug_spawn_toolgun)\n"), empty));
	// };
}

// vr_toolgun.qc:156
void VR_Toolgun_Remove (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Toolgun_Remove, 2);
	// if(e == world || (e.flags & FL_CLIENT))
	if (e == G->world.ofs () || (float)((int)E(e)->flags & (int)G->FL_CLIENT_))
	{
		// return;
		return;
	}
	// VR_Scene_Remove(e);
	qc::VR_Scene_Remove(e);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Toolgun_Precache ()
{
	float *const qg = qcvm->globals;
	qc::VR_Toolgun_Precache ();
	QCPP_DONEG();
}
void VR_SpawnLive_Finish ()
{
	float *const qg = qcvm->globals;
	qc::VR_SpawnLive_Finish ();
	QCPP_DONEG();
}
void weapon_toolgun ()
{
	float *const qg = qcvm->globals;
	qc::weapon_toolgun ();
	QCPP_DONEG();
}
void VR_Toolgun_SpawnInHolster ()
{
	float *const qg = qcvm->globals;
	qc::VR_Toolgun_SpawnInHolster ();
	QCPP_DONEG();
}
void VR_Toolgun_Remove ()
{
	float *const qg = qcvm->globals;
	qc::VR_Toolgun_Remove (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
