// vr_ad_melee.cpp -- the game code of QuakeC's vr_ad_melee.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_ad.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_ad_melee.h"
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
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int remove = 14;
constexpr int precache_sound = 18;
constexpr int precache_model = 19;
constexpr int makevectors = 2;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int bprint = 21;
constexpr int modelbounds = 201;
constexpr int setsize = 5;
constexpr int traceline = 15;
constexpr int vectoangles = 44;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int nextent = 41;
constexpr int findradius = 20;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ADMelee_ForClass = 19686;
constexpr int VR_ADMelee_Ensure = 19687;
constexpr int VR_ADMelee_Prepare = 19688;
constexpr int VR_ADMelee_Placed = 19689;
constexpr int VR_ADMelee_EnsureCarried = 19690;
constexpr int VR_ADMelee_DropOne = 19691;
constexpr int VR_ADMelee_KnightSwordOf = 19692;
constexpr int VR_ADMelee_PhantomDrop = 19693;
constexpr int VR_ADMelee_Drop = 19694;
constexpr int VR_Flail_Rattle = 19695;
constexpr int VR_Flail_Hit = 19696;
constexpr int VR_FlailHead_IsFlail = 19697;
constexpr int VR_FlailHead_Of = 19698;
constexpr int VR_FlailHead_Handle = 19699;
constexpr int VR_FlailHead_Think = 19700;
constexpr int VR_FlailHead_Impact = 19701;
constexpr int VR_FlailHead_Attach = 19702;
constexpr int VR_FlailHead_Taken = 19703;
constexpr int VR_FlailHead_Frame = 19704;
constexpr int VR_ADMelee_Report = 19705;
constexpr int VR_ADMelee_Take = 19706;
constexpr int VR_ADMelee_Hand = 19707;
constexpr int VR_ADMelee_Blow = 19708;
constexpr int VR_ADMelee_Hold = 19709;
constexpr int VR_ADMelee_ClassOf = 19710;
constexpr int VR_ADMelee_Finish = 19711;
constexpr int VR_ADMelee_Think = 19712;
constexpr int VR_ADMelee_Carried = 19713;
constexpr int VR_ADMelee_TakeNearest = 19714;
constexpr int VR_ADMelee_ReportCarried = 19715;
constexpr int VR_ADMelee_CurveTest = 19716;
constexpr int VR_ADMelee_HolsterTest = 19717;
constexpr int VR_FlailHead_Nearest = 19718;
constexpr int VR_FlailHead_Test = 19719;
constexpr int AD_MeleeTest = 19720;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_ad_melee.qc:25
float VR_ADMelee_ForClass (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_ForClass, 2);
	// if(t == ad_CT_MONDFURY)    { return VR_ADMELEE_FURY; }
	if (t == G->ad_CT_MONDFURY)
	{
		return G->TRUE_;
	}
	// if(t == ad_CT_MONDKNIGHT)  { return VR_ADMELEE_DKNIGHT; }
	if (t == G->ad_CT_MONDKNIGHT)
	{
		return G->VR_ATT_DAGGER_;
	}
	// if(t == ad_CT_MONZOMBIEK)  { return VR_ADMELEE_ZKNIGHT; }
	if (t == G->ad_CT_MONZOMBIEK)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(t == ad_CT_MONDGUARD)   { return VR_ADMELEE_DGUARD; }
	if (t == G->VR_LEAN_RANGE_)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(t == ad_CT_MONHOGREHAM) { return VR_ADMELEE_HAMMER; }
	if (t == G->ad_CT_MONHOGREHAM)
	{
		return G->AID_LAVA_NAILS_;
	}
	// if(t == ad_CT_MONHOGREMAC) { return VR_ADMELEE_MACE; }
	if (t == G->VR_RT_GIVEUP_)
	{
		return G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	// if(t == ad_CT_MONDPRINCE)  { return VR_ADMELEE_DPRINCE; }
	if (t == G->ad_CT_MONDPRINCE)
	{
		return G->FL_CLIENT_;
	}
	// if(t == ad_CT_MONJUSTICE)  { return VR_ADMELEE_JUSTICE; }
	if (t == G->ad_CT_MONJUSTICE)
	{
		return G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	}
	// if(t == ad_CT_MONJUDGE)    { return VR_ADMELEE_JUDGE; }
	if (t == G->ad_CT_MONJUDGE)
	{
		return G->MOVETYPE_BOUNCE_;
	}
	// if(t == ad_CT_MONDSERG)    { return VR_ADMELEE_FLAIL; }
	if (t == G->ad_CT_MONDSERG)
	{
		return G->IID_WETSUIT_;
	}
	// return 0;
	return 0.0f;
}

// vr_ad_melee.qc:42
void VR_ADMelee_Ensure (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Ensure, 2);
	int e;
	// if(xKind <= 0)
	if (xKind <= 0.0f)
	{
		// return;
		return;
	}
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// setmodel(e, VR_ADMelee_Model(xKind));
	I(OFS_RETURN) = qc::VR_ADMelee_Model(xKind);
	QBUILTIN(qb::setmodel, e, F(OFS_RETURN));
	// remove(e);
	QBUILTIN(qb::remove, e);
	// if(xKind == VR_ADMELEE_FLAIL && cvar_hget(cvarh_vr_ad_mounted))
	if (xKind == G->IID_WETSUIT_ && qbi::cvar_hget(G->cvarh_vr_ad_mounted))
	{
		// precache_sound("gibs/gibchain.wav"); // (its chain's rattle: VR_Flail_Rattle)
		QBUILTIN(qb::precache_sound, QSTR(67573, "gibs/gibchain.wav"));
		// precache_model("progs/w_blueflail.mdl#flailhead"); // (its head lying about: VR_FlailHead_Attach)
		QBUILTIN(qb::precache_model, QSTR(70810, "progs/w_blueflail.mdl#flailhead"));
	}
	// };
}

// vr_ad_melee.qc:58
void VR_ADMelee_Prepare (float xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Prepare, 2);
	bool t0;
	// if(cvar_hget(cvarh_vr_admelee_drops))
	t0 = qbi::cvar_hget(G->cvarh_vr_admelee_drops) != 0.0f;
	if (t0)
	{
		// VR_ADMelee_Ensure(VR_ADMelee_ForClass(xClass));
		qc::VR_ADMelee_Ensure(qc::VR_ADMelee_ForClass(xClass));
	}
	// };
}

// vr_ad_melee.qc:66
void VR_ADMelee_Placed (float wid, float xFlags)
{
	const FnFrame frame (fnum::VR_ADMelee_Placed, 2);
	// if(wid == WID_SWORD)
	if (wid == 13.0f)
	{
		// VR_ADMelee_Ensure(VR_ADMelee_Kind(xFlags));
		qc::VR_ADMelee_Ensure(qc::VR_ADMelee_Kind(xFlags));
	}
	// };
}

// vr_ad_melee.qc:76
void VR_ADMelee_EnsureCarried (int p)
{
	const FnFrame frame (fnum::VR_ADMelee_EnsureCarried, 3);
	// VR_ADMelee_Placed(p.weapon, p.weaponflags);
	qc::VR_ADMelee_Placed(E(p)->weapon, E(p)->weaponflags);
	// VR_ADMelee_Placed(p.weapon2, p.weaponflags2);
	qc::VR_ADMelee_Placed(E(p)->weapon2, E(p)->weaponflags2);
	// VR_ADMelee_Placed(p.holsterweapon0, p.holsterweaponflags0);
	qc::VR_ADMelee_Placed(E(p)->holsterweapon0, E(p)->holsterweaponflags0);
	// VR_ADMelee_Placed(p.holsterweapon1, p.holsterweaponflags1);
	qc::VR_ADMelee_Placed(E(p)->holsterweapon1, E(p)->holsterweaponflags1);
	// VR_ADMelee_Placed(p.holsterweapon2, p.holsterweaponflags2);
	qc::VR_ADMelee_Placed(E(p)->holsterweapon2, E(p)->holsterweaponflags2);
	// VR_ADMelee_Placed(p.holsterweapon3, p.holsterweaponflags3);
	qc::VR_ADMelee_Placed(E(p)->holsterweapon3, E(p)->holsterweaponflags3);
	// VR_ADMelee_Placed(p.holsterweapon4, p.holsterweaponflags4);
	qc::VR_ADMelee_Placed(E(p)->holsterweapon4, E(p)->holsterweaponflags4);
	// VR_ADMelee_Placed(p.holsterweapon5, p.holsterweaponflags5);
	qc::VR_ADMelee_Placed(E(p)->holsterweapon5, E(p)->holsterweaponflags5);
	// };
}

// vr_ad_melee.qc:89
void VR_ADMelee_DropOne (float xKind, float xSide)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_DropOne, 2);
	const Ent self = game::self ();
	float t0, t1;
	int w;
	glm::vec3 at, ternary, vel, v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// vector at = self.origin + v_forward * 10 + v_right * (8 * xSide) + (VR_ADMelee_Heavy(xKind) ? '0 0 16' : '0 0 8');
	v0 = self->origin + (G->v_forward * 10.0f);
	v0 = v0 + (G->v_right * (8.0f * xSide));
	t0 = qc::VR_ADMelee_Heavy(xKind) != 0.0f;
	if (QI(t0))
	{
		ternary = glm::vec3(0.0f, 0.0f, 16.0f);
	}
	else
	{
		ternary = glm::vec3(0.0f, 0.0f, 8.0f);
	}
	at = v0 + ternary;
	// vector vel = v_forward * 60 + v_right * (xSide * 30 + crandom() * 20) + '0 0 120';
	v0 = G->v_forward * 60.0f;
	t0 = xSide * 30.0f;
	t1 = qc::crandom() * 20.0f;
	vel = (v0 + (G->v_right * (t0 + t1))) + glm::vec3(0.0f, 0.0f, 120.0f);
	// entity w = CreateThrownWeapon(self, WID_SWORD, VR_ADMelee_Flags(xKind), WeaponInst_New(0),
	F(OFS_RETURN) = qc::VR_ADMelee_Flags(xKind);
	t0 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	// at, self.angles, vel, randomVec(60),
	t1 = F(OFS_RETURN);
	QSETV(OFS_RETURN, qc::randomVec(60.0f));
	// WeaponIdToThrowDamage(WID_SWORD));
	v0 = QV(OFS_RETURN);
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(13.0f);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = F(OFS_RETURN);
	w = QCALLI(qc::CreateThrownWeapon, G->self, 13.0f, t0, t1, at, self->angles, vel, v0);
	// VR_EnemyHeld_Scenery(w); // (vr_enemy_held_drops 0)
	qc::VR_EnemyHeld_Scenery(w);
	// if(w != world)
	if (w != G->world.ofs ())
	{
		// vr_admelee_dropped++;
		G->vr_admelee_dropped = G->vr_admelee_dropped + 1.0f;
	}
	// };
}

// vr_ad_melee.qc:108
float VR_ADMelee_KnightSwordOf (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_KnightSwordOf, 2);
	bool t0;
	// if(t == ad_CT_MONKNIGHT) { return 1; }
	if (t == G->ad_CT_MONKNIGHT)
	{
		return 1.0f;
	}
	// if(t == ad_CT_MONHELLK || t == ad_CT_MONDLORD || t == ad_CT_MONDGUARDQ) { return 2; }
	t0 = (t == G->VR_ESHOVE_DECEL_) || (t == G->ad_CT_MONDLORD);
	if (t0 || (t == G->ad_CT_MONDGUARDQ))
	{
		return 2.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_ad_melee.qc:117
float VR_ADMelee_PhantomDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_PhantomDrop, 2);
	const Ent self = game::self ();
	int t1 = I(86831); // (read before written on a path: the VM's slot)
	bool t0;
	// if(!cvar_hget(cvarh_vr_admelee_drops) || self.classname != "monster_sword")
	t0 = !qbi::cvar_hget(G->cvarh_vr_admelee_drops);
	if (!t0)
	{
		t1 = QI(QCPP_SNE(self->classname, QSTR(53775, "monster_sword")));
	}
	if (t0 || QF(t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_ADMelee_DropOne(VR_ADMELEE_PHANTOM, 1);
	qc::VR_ADMelee_DropOne(G->AID_PLASMA_, 1.0f);
	// dprint(sprintf("admelee: %s drops its %s\n", self.classname, VR_ADMelee_Name(VR_ADMELEE_PHANTOM)));
	I(OFS_RETURN) = qc::VR_ADMelee_Name(G->AID_PLASMA_);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70811, "admelee: %s drops its %s\n"), self->classname.bits (), F(OFS_RETURN)));
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_melee.qc:128
void VR_ADMelee_Drop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Drop, 2);
	const Ent self = game::self ();
	float ks, kind, t0, t1;
	int ternary, ternary_77502;
	// if(!cvar_hget(cvarh_vr_admelee_drops))
	t0 = qbi::cvar_hget(G->cvarh_vr_admelee_drops);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// if(self.classname == "monster_sword") // (AD's: its class is its knight's, its sword no knight's sword)
	if (QCPP_SEQ(self->classname, QSTR(53775, "monster_sword")))
	{
		// if(VR_ADMelee_PhantomDrop())
		t0 = qc::VR_ADMelee_PhantomDrop() != 0.0f;
		if (QI(t0))
		{
			// self.ad_gib1mdl = self.ad_gib2mdl = self.ad_gib3mdl = ad_string_null;
			self.set (&qfields::ad_gib3mdl, G->ad_string_null);
			self.set (&qfields::ad_gib2mdl, G->ad_string_null);
			self.set (&qfields::ad_gib1mdl, G->ad_string_null);
			// setmodel(self, ad_string_null);
			QBUILTIN(qb::setmodel, G->self, G->ad_string_null);
		}
		// return;
		return;
	}
	// float ks = VR_ADMelee_KnightSwordOf(self.ad_classtype);
	ks = qc::VR_ADMelee_KnightSwordOf(self->ad_classtype);
	// if(ks)
	if (ks != 0.0f)
	{
		// VR_DropKnightSword(ks == 2);
		qc::VR_DropKnightSword(float(ks == 2.0f));
		// vr_admelee_dropped++;
		G->vr_admelee_dropped = G->vr_admelee_dropped + 1.0f;
		// if(self.ad_classtype == ad_CT_MONDLORD)
		if (self->ad_classtype == G->ad_CT_MONDLORD)
		{
			// self.ad_gib2mdl = ad_string_null; // (the death lord's sword is its second gib, its head the first)
			self.set (&qfields::ad_gib2mdl, G->ad_string_null);
			// else
			// self.ad_gib1mdl = ad_string_null;
		}
		else
		{
			self.set (&qfields::ad_gib1mdl, G->ad_string_null);
			// dprint(sprintf("admelee: %s drops a %s\n", self.classname, ks == 2 ? "hell knight's sword" : "knight's sword"));
		}
		if (ks == 2.0f)
		{
			ternary = QSTR(70813, "hell knight's sword");
		}
		else
		{
			ternary = QSTR(59826, "knight's sword");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70812, "admelee: %s drops a %s\n"), self->classname.bits (), ternary));
		// return;
		return;
	}
	// float kind = VR_ADMelee_ForClass(self.ad_classtype);
	kind = qc::VR_ADMelee_ForClass(self->ad_classtype);
	// if(!kind)
	if (!QI(kind))
	{
		// return;
		return;
	}
	// VR_ADMelee_DropOne(kind, 1);
	qc::VR_ADMelee_DropOne(kind, 1.0f);
	// self.ad_gib1mdl = ad_string_null; // (it fell as ours: AD's gibs throw no second one)
	self.set (&qfields::ad_gib1mdl, G->ad_string_null);
	// if(kind == VR_ADMELEE_FURY)
	if (kind == G->TRUE_)
	{
		// VR_ADMelee_DropOne(kind, -1); // (its left hand's)
		qc::VR_ADMelee_DropOne(kind, -1.0f);
		// self.ad_gib2mdl = ad_string_null;
		self.set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	// dprint(sprintf("admelee: %s drops its %s%s\n", self.classname, VR_ADMelee_Name(kind), kind == VR_ADMELEE_FURY ? " (two)" : ""));
	I(OFS_RETURN) = qc::VR_ADMelee_Name(kind);
	t1 = F(OFS_RETURN);
	if (kind == G->TRUE_)
	{
		ternary_77502 = QSTR(70815, " (two)");
	}
	else
	{
		ternary_77502 = QSTR(53425, "");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70814, "admelee: %s drops its %s%s\n"), self->classname.bits (), t1, ternary_77502));
	// };
}

// vr_ad_melee.qc:190
void VR_Flail_Rattle (int p, float, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flail_Rattle, 2);
	// if(!cvar_hget(cvarh_vr_flail_rattle) || !cvar_hget(cvarh_vr_ad_mounted))
	if (!qbi::cvar_hget(G->cvarh_vr_flail_rattle) || !qbi::cvar_hget(G->cvarh_vr_ad_mounted))
	{
		// return;
		return;
	}
	// vr_flail_rattles++;
	G->vr_flail_rattles = G->vr_flail_rattles + 1.0f;
	// sound(p, CHAN_AUTO, VR_FLAIL_RATTLE, min(1, cvar_hget(cvarh_vr_flail_rattle) * (0.25 + xSpeed / 25)), ATTN_NORM);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flail_rattle);
	F(OFS_RETURN) = qbi::min_(1.0f, F(OFS_RETURN) * (0.25f + (xSpeed / 25.0f)));
	qc::sound(p, G->cVR_OffHand, G->VR_FLAIL_RATTLE_, F(OFS_RETURN), G->TRUE_);
	// };
}

// vr_ad_melee.qc:202
void VR_Flail_Hit (int p, float xHand, int t, glm::vec3 xAt, glm::vec3 xDir, float xSpeed, float xMass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Flail_Hit, 2);
	float t1 = F(77535); // (read before written on a path: the VM's slot)
	float t6 = F(86836); // (read before written on a path: the VM's slot)
	float least, xBoth, dmg, ternary, most, strength, counter, speed, dmgSpeed, before, t0, t3;
	int was, b, cEnt, ternary_77532, ternary_77533;
	glm::vec3 cPos, cDir, cNormal;
	// float least = max(0, cvar_hget(cvarh_vr_flail_min_speed));
	least = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flail_min_speed));
	// if(xSpeed <= least || p.health <= 0 || !(p.flags & FL_CLIENT))
	t0 = xSpeed <= least;
	if (!QI(t0))
	{
		t1 = E(p)->health <= 0.0f;
	}
	if ((t0 || t1) || !(float)((int)E(p)->flags & (int)G->FL_CLIENT_))
	{
		// return;
		return;
	}
	// float xBoth = VRGet2HAiming(p) && VRIsHandEmpty(p, VRGetOtherHand(xHand)); // (the other hand on its handle)
	t3 = !(!(float)((int)E(p)->vrbits0 & (int)G->FL_MONSTER_));
	if (t3 != 0.0f)
	{
		t6 = xHand == G->cVR_OffHand;
		F(OFS_RETURN) = qc::VRIsHandEmpty(p, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + t6);
	}
	xBoth = t3 && F(OFS_RETURN);
	// if(t != world && !t.takedamage && t.solid != SOLID_BSP)
	t3 = t != G->world.ofs ();
	if (QI(t3))
	{
		t6 = !E(t)->takedamage;
	}
	t3 = t3 && t6;
	if (QI(t3))
	{
		t6 = E(t)->solid != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (t3 && t6)
	{
		// return; // (a prop that takes no damage: the head knocks it, in the physics)
		return;
	}
	// float dmg = cvar_hget(cvarh_vr_flail_damage) * xMass * (xSpeed - least) * (xBoth ? max(0, cvar_hget(cvarh_vr_flail_2h)) : 1);
	t3 = qbi::cvar_hget(G->cvarh_vr_flail_damage) * xMass;
	t3 = t3 * (xSpeed - least);
	if (xBoth != 0.0f)
	{
		t6 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flail_2h));
		ternary = t6;
	}
	else
	{
		ternary = 1.0f;
	}
	dmg = t3 * ternary;
	// float most = max(0, cvar_hget(cvarh_vr_flail_max_damage));
	most = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_flail_max_damage));
	// dmg = min(max(dmg, max(0, cvar_hget(cvarh_vr_flail_min_damage))), most);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flail_min_damage);
	dmg = qbi::min_(qbi::max_(dmg, qbi::max_(0.0f, F(OFS_RETURN))), most);
	// if(dmg <= 0)
	if (dmg <= 0.0f)
	{
		// return;
		return;
	}
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow(xHand);
	// entity cEnt = b.mh_c_ent;
	cEnt = E(b)->mh_c_ent.ofs ();
	// vector cPos = b.mh_c_pos;
	cPos = E(b)->mh_c_pos;
	// vector cDir = b.mh_c_dir;
	cDir = E(b)->mh_c_dir;
	// vector cNormal = b.mh_c_normal;
	cNormal = E(b)->mh_c_normal;
	// float strength = b.mh_strength;
	strength = E(b)->mh_strength;
	// float counter = b.mh_counter;
	counter = E(b)->mh_counter;
	// float speed = b.mh_speed;
	speed = E(b)->mh_speed;
	// float dmgSpeed = b.mh_dmgspeed;
	dmgSpeed = E(b)->mh_dmgspeed;
	// b.mh_c_ent = t;
	Ent (b).set (&qfields::mh_c_ent, Ent (t));
	// b.mh_c_pos = xAt;
	Ent (b).set (&qfields::mh_c_pos, xAt);
	// b.mh_c_dir = normalize(xDir);
	QSETV(OFS_RETURN, qbi::normalize(xDir));
	Ent (b).set (&qfields::mh_c_dir, QV(OFS_RETURN));
	// b.mh_c_normal = -b.mh_c_dir;
	Ent (b).set (&qfields::mh_c_normal, glm::vec3(0.0f, 0.0f, 0.0f) - E(b)->mh_c_dir);
	// b.mh_strength = 1;
	Ent (b).set (&qfields::mh_strength, 1.0f);
	// b.mh_counter = 0;
	Ent (b).set (&qfields::mh_counter, 0.0f);
	// b.mh_speed = xSpeed;
	Ent (b).set (&qfields::mh_speed, xSpeed);
	// b.mh_dmgspeed = xSpeed;
	Ent (b).set (&qfields::mh_dmgspeed, xSpeed);
	// VRSetMeleeHitSoundPlayed(xHand, FALSE);
	qc::VRSetMeleeHitSoundPlayed(xHand, G->cVR_OffHand);
	// VR_Hit_Begin(QVR_HITKIND_MELEE, xHand, '0 0 0', '0 0 0');
	qc::VR_Hit_Begin(G->TRUE_, xHand, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// vr_mdmg_core = 0; // (no strength cap: its damage is its own)
	G->vr_mdmg_core = 0.0f;
	// vr_melee_blunt = TRUE;
	G->vr_melee_blunt = G->TRUE_;
	// vr_sgib_at = xAt;
	G->vr_sgib_at = xAt;
	// vr_melee_blowhand = xHand + 1;
	G->vr_melee_blowhand = xHand + 1.0f;
	// vr_flail_damage = dmg;
	G->vr_flail_damage = dmg;
	// float before = t.health;
	before = E(t)->health;
	// VR_Flail_Rattle(p, xHand, xSpeed);
	qc::VR_Flail_Rattle(p, xHand, xSpeed);
	// W_SwordMelee(xHand);
	qc::W_SwordMelee(xHand);
	// vr_flail_damage = 0;
	G->vr_flail_damage = 0.0f;
	// vr_melee_blowhand = 0;
	G->vr_melee_blowhand = 0.0f;
	// vr_melee_blunt = FALSE;
	G->vr_melee_blunt = G->cVR_OffHand;
	// vr_sgib_at = '0 0 0';
	G->vr_sgib_at = glm::vec3(0.0f, 0.0f, 0.0f);
	// VR_Hit_End();
	qc::VR_Hit_End();
	// b.mh_c_ent = cEnt;
	Ent (b).set (&qfields::mh_c_ent, Ent (cEnt));
	// b.mh_c_pos = cPos;
	Ent (b).set (&qfields::mh_c_pos, cPos);
	// b.mh_c_dir = cDir;
	Ent (b).set (&qfields::mh_c_dir, cDir);
	// b.mh_c_normal = cNormal;
	Ent (b).set (&qfields::mh_c_normal, cNormal);
	// b.mh_strength = strength;
	Ent (b).set (&qfields::mh_strength, strength);
	// b.mh_counter = counter;
	Ent (b).set (&qfields::mh_counter, counter);
	// b.mh_speed = speed;
	Ent (b).set (&qfields::mh_speed, speed);
	// b.mh_dmgspeed = dmgSpeed;
	Ent (b).set (&qfields::mh_dmgspeed, dmgSpeed);
	// self = was;
	G->self = Ent (was);
	// vr_flail_hits++;
	G->vr_flail_hits = G->vr_flail_hits + 1.0f;
	// vr_flail_last = dmg;
	G->vr_flail_last = dmg;
	// vr_flail_last_speed = xSpeed;
	G->vr_flail_last_speed = xSpeed;
	// if(cvar_hget(cvarh_vr_flail_debug))
	t3 = qbi::cvar_hget(G->cvarh_vr_flail_debug) != 0.0f;
	if (QI(t3))
	{
		// t == world ? "the level" : t.classname, xSpeed, xMass, xBoth ? ", two hands" : "", dmg, before));
		if (t == G->world.ofs ())
		{
			ternary_77532 = QSTR(54288, "the level");
		}
		else
		{
			ternary_77532 = E(t)->classname.id ();
		}
		if (xBoth != 0.0f)
		{
			ternary_77533 = QSTR(53787, ", two hands");
		}
		else
		{
			ternary_77533 = QSTR(53425, "");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70816, "flail: hand %g hit %s at %.1f m/s, %.1f kg%s: damage %.1f (h..."), xHand, ternary_77532, xSpeed, xMass, ternary_77533, dmg, before));
	}
	// };
}

// vr_ad_melee.qc:296
float VR_FlailHead_IsFlail (int w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_IsFlail, 3);
	float t1 = F(86836); // (read before written on a path: the VM's slot)
	int t0;
	// return w.classname == "thrown_weapon" && w.weapon == WID_SWORD && VR_ADMelee_Kind(w.weaponflags) == VR_ADMELEE_FLAIL;
	t0 = QI(QCPP_SEQ(E(w)->classname, QSTR(53762, "thrown_weapon")));
	if (t0)
	{
		t1 = E(w)->weapon == 13.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_ADMelee_Kind(E(w)->weaponflags);
		t1 = F(OFS_RETURN) == G->IID_WETSUIT_;
	}
	return QF(t0) && t1;
}

// vr_ad_melee.qc:302
int VR_FlailHead_Of (int w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Of, 3);
	float t1 = F(86836); // (read before written on a path: the VM's slot)
	int h;
	bool t0;
	// entity h = w.vr_fuellink;
	h = E(w)->vr_fuellink.ofs ();
	// if(!h || !h.modelindex || h.classname != "vr_flailhead" || h.vr_fuellink != w)
	t0 = QCPP_ENOT(h);
	if (!t0)
	{
		t1 = !E(h)->modelindex;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = QCPP_SNE(E(h)->classname, QSTR(70817, "vr_flailhead"));
	}
	if ((t0 || t1) || E(h)->vr_fuellink.ofs () != w)
	{
		// return world;
		return G->world.ofs ();
	}
	// return h;
	return h;
}

// vr_ad_melee.qc:313
int VR_FlailHead_Handle (int h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Handle, 3);
	float t1 = F(86836); // (read before written on a path: the VM's slot)
	int w;
	bool t0;
	// entity w = h.vr_fuellink;
	w = E(h)->vr_fuellink.ofs ();
	// if(!w || !w.modelindex || w.vr_fuellink != h || !VR_FlailHead_IsFlail(w))
	t0 = QCPP_ENOT(w);
	if (!t0)
	{
		t1 = !E(w)->modelindex;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = E(w)->vr_fuellink.ofs () != h;
	}
	if ((t0 || t1) || !qc::VR_FlailHead_IsFlail(w))
	{
		// return world;
		return G->world.ofs ();
	}
	// return w;
	return w;
}

// vr_ad_melee.qc:323
void VR_FlailHead_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Think, 2);
	const Ent self = game::self ();
	float t1 = F(86836); // (read before written on a path: the VM's slot)
	float t0;
	int w;
	// entity w = VR_FlailHead_Handle(self);
	w = qc::VR_FlailHead_Handle(G->self.ofs ());
	// if(!w || !cvar_hget(cvarh_vr_flail_world))
	t0 = QCPP_ENOT(w);
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_flail_world);
	}
	if (t0 || t1)
	{
		// if(w)
		if (w)
		{
			// w.vr_fuellink = world;
			Ent (w).set (&qfields::vr_fuellink, G->world);
		}
		// if(cvar_hget(cvarh_developer))
		t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
		if (QI(t0))
		{
			// dprint(sprintf("admelee: a flail's head at %v goes with its handle\n", self.origin));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70818, "admelee: a flail's head at %v goes with its handle\n"), self->origin));
		}
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(self.vr_flailhead_grace && time >= self.vr_flailhead_grace)
	t0 = self->vr_flailhead_grace;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = G->time >= self->vr_flailhead_grace;
	}
	if (t0 && t1)
	{
		// self.vr_flailhead_grace = 0;
		self.set (&qfields::vr_flailhead_grace, 0.0f);
		// self.owner = w; // (it meets its dropper again; its handle never: the rope's joint keeps them apart)
		self.set (&qfields::owner, Ent (w));
	}
	// self.nextthink = time + 0.01;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// };
}

// vr_ad_melee.qc:353
void VR_FlailHead_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Impact, 2);
	float ternary, spare, t0, t1, t2;
	int t3 = I(86838); // (read before written on a path: the VM's slot)
	int w, was;
	// entity w = VR_FlailHead_Handle(self);
	w = qc::VR_FlailHead_Handle(G->self.ofs ());
	// if(cvar_hget(cvarh_developer) && other != world)
	t0 = qbi::cvar_hget(G->cvarh_developer);
	t1 = G->other != G->world;
	if (t0 && t1)
	{
		// self.owner.classname, self.vr_flailhead_grace ? self.vr_flailhead_grace - time : 0));
		t0 = E(G->self)->owner.bits ();
		t1 = E(G->self)->vr_flailhead_grace != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->self)->vr_flailhead_grace;
			ternary = t1 - G->time;
		}
		else
		{
			ternary = 0.0f;
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70819, "admelee: a flail's head met %s at %.1f m/s (its owner %s, gr..."), E(G->other)->classname.bits (), xSpeed, E(QI(t0))->classname.bits (), ternary));
	}
	// if(other != world && ((self.vr_flailhead_grace && other == self.owner) || (w && w.fg_state != 0 && other == w.fg_player)))
	t0 = G->other != G->world;
	if (QI(t0))
	{
		t1 = E(G->self)->vr_flailhead_grace;
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = G->other == E(G->self)->owner;
		}
		t1 = t1 && t2;
		if (!QI(t1))
		{
			if (w)
			{
				t2 = E(w)->fg_state != 0.0f;
			}
			t2 = QF(w) && t2;
			if (QI(t2))
			{
				t3 = QI(G->other == E(w)->fg_player);
			}
			t2 = t2 && QF(t3);
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// vr_flailhead_spared++;
		G->vr_flailhead_spared = G->vr_flailhead_spared + 1.0f;
		// return;
		return;
	}
	// entity was = self.owner;
	was = E(G->self)->owner.ofs ();
	// float spare = self.vr_flailhead_grace > 0 && self.throwhit != QVR_THROWHIT_NEVER_HIT;
	spare = E(G->self)->vr_flailhead_grace > 0.0f && E(G->self)->throwhit != G->cVR_OffHand;
	// VR_SolidProp_Impact(xSpeed);
	qc::VR_SolidProp_Impact(xSpeed);
	// if(spare && self.owner != was)
	t0 = spare != 0.0f;
	if (QI(t0))
	{
		t0 = E(G->self)->owner.ofs () != was;
	}
	if (spare && t0)
	{
		// self.owner = was;
		game::self ().set (&qfields::owner, Ent (was));
	}
	// };
}

// vr_ad_melee.qc:375
void VR_FlailHead_Attach (int xGun, int xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Attach, 2);
	float t1 = F(86836); // (read before written on a path: the VM's slot)
	float dm, ternary, doff, ternary_77511, t0;
	int h, ternary_77512;
	glm::vec3 at, vel, v0;
	// if(!VR_FlailHead_IsFlail(xGun) || !cvar_hget(cvarh_vr_flail_world) || !cvar_hget(cvarh_vr_ad_mounted) || VR_FlailHead_Of(xGun))
	t0 = !qc::VR_FlailHead_IsFlail(xGun);
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_flail_world);
	}
	t0 = (t0 || t1) || !qbi::cvar_hget(G->cvarh_vr_ad_mounted);
	if (!QI(t0))
	{
		I(OFS_RETURN) = qc::VR_FlailHead_Of(xGun);
	}
	if (t0 || F(OFS_RETURN))
	{
		// return; // (without AD's data there is no head to make: the handle is the knight's sword standing in)
		return;
	}
	// entity h = spawn();
	h = QBUILTINI(qb::spawn);
	// h.classname = "vr_flailhead";
	Ent (h).set (&qfields::classname, game::Str (QSTR(70817, "vr_flailhead")));
	// h.netname = "flail head";
	Ent (h).set (&qfields::netname, game::Str (QSTR(70820, "flail head")));
	// h.movetype = MOVETYPE_TOSS;
	Ent (h).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// h.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (h).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// setmodel(h, VR_FLAILHEAD_MODEL);
	QBUILTIN(qb::setmodel, h, G->VR_FLAILHEAD_MODEL_);
	// setsize(h, modelbounds(h, 0), modelbounds(h, 1));
	QBUILTIN(qb::modelbounds, h, 0.0f);
	v0 = QV(OFS_RETURN);
	QBUILTIN(qb::modelbounds, h, 1.0f);
	QBUILTIN(qb::setsize, h, v0, QV(OFS_RETURN));
	// h.owner = xGun;
	Ent (h).set (&qfields::owner, Ent (xGun));
	// vector at = '0 0 0', vel = '0 0 0';
	at = glm::vec3(0.0f, 0.0f, 0.0f);
	vel = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(xFrom.flags & FL_CLIENT)
	if ((float)((int)E(xFrom)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// float dm = xFrom.vr_flail_head != '0 0 0' ? vlen(xFrom.vr_flail_head - xGun.origin) : 1000000;
		if (qvne(E(xFrom)->vr_flail_head, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			t0 = qbi::vlen(E(xFrom)->vr_flail_head - E(xGun)->origin);
			ternary = t0;
		}
		else
		{
			ternary = 1000000.0f;
		}
		dm = ternary;
		// float doff = xFrom.vr_flail_offhead != '0 0 0' ? vlen(xFrom.vr_flail_offhead - xGun.origin) : 1000000;
		if (qvne(E(xFrom)->vr_flail_offhead, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			t0 = qbi::vlen(E(xFrom)->vr_flail_offhead - E(xGun)->origin);
			ternary_77511 = t0;
		}
		else
		{
			ternary_77511 = 1000000.0f;
		}
		doff = ternary_77511;
		// if(dm < 1000000 && dm <= doff)
		if ((dm < 1000000.0f) && (dm <= doff))
		{
			// at = xFrom.vr_flail_head;
			at = E(xFrom)->vr_flail_head;
			// vel = xFrom.vr_flail_headvel;
			vel = E(xFrom)->vr_flail_headvel;
			// xFrom.vr_flail_head = '0 0 0'; // (taken: not a second flail's)
			Ent (xFrom).set (&qfields::vr_flail_head, glm::vec3(0.0f, 0.0f, 0.0f));
			// else if(doff < 1000000)
		}
		else if (doff < 1000000.0f)
		{
			// at = xFrom.vr_flail_offhead;
			at = E(xFrom)->vr_flail_offhead;
			// vel = xFrom.vr_flail_offheadvel;
			vel = E(xFrom)->vr_flail_offheadvel;
			// xFrom.vr_flail_offhead = '0 0 0';
			Ent (xFrom).set (&qfields::vr_flail_offhead, glm::vec3(0.0f, 0.0f, 0.0f));
		}
		// if(at != '0 0 0')
	}
	if (qvne(at, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// h.owner = xFrom; // (out of his body before it meets it)
		Ent (h).set (&qfields::owner, Ent (xFrom));
		// h.vr_flailhead_grace = time + 1;
		Ent (h).set (&qfields::vr_flailhead_grace, G->time + 1.0f);
		// vr_flailhead_handed++;
		G->vr_flailhead_handed = G->vr_flailhead_handed + 1.0f;
		// else
		// makevectors('0 1 0' * xGun.angles_y);
	}
	else
	{
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(xGun)->angles.y);
		// at = xGun.origin + v_right * min(24, max(2, cvar_hget(cvarh_vr_flail_chain) * VRMetersToUnits() * 0.9)) + '0 0 4';
		v0 = E(xGun)->origin;
		t0 = qbi::cvar_hget(G->cvarh_vr_flail_chain);
		t0 = t0 * qc::VRMetersToUnits();
		F(OFS_RETURN) = qbi::max_(2.0f, t0 * 0.899999976f);
		at = (v0 + (G->v_right * qbi::min_(24.0f, F(OFS_RETURN)))) + glm::vec3(0.0f, 0.0f, 4.0f);
		// traceline(xGun.origin, at, TRUE, xGun);
		QBUILTIN(qb::traceline, E(xGun)->origin, at, G->TRUE_, xGun);
		// if(trace_fraction < 1)
		if (G->trace_fraction < 1.0f)
		{
			// at = xGun.origin + (trace_endpos - xGun.origin) * 0.7; // (short of a wall)
			at = E(xGun)->origin + ((G->trace_endpos - E(xGun)->origin) * 0.699999988f);
		}
		// vel = xGun.velocity;
		vel = E(xGun)->velocity;
		// if(xFrom.flags & FL_MONSTER)
		if ((float)((int)E(xFrom)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// h.owner = xFrom; // (a monster's drop or throw: out of its body before it meets it)
			Ent (h).set (&qfields::owner, Ent (xFrom));
			// h.vr_flailhead_grace = time + 1;
			Ent (h).set (&qfields::vr_flailhead_grace, G->time + 1.0f);
		}
		// h.vr_monster_drop = xGun.vr_monster_drop; // (a monster's: not on a player just yet, as its handle: VR_Prop_Flung)
	}
	Ent (h).set (&qfields::vr_monster_drop, E(xGun)->vr_monster_drop);
	// h.angles = vectoangles(xGun.origin - at); // (its ring, +x, towards the handle)
	QBUILTIN(qb::vectoangles, E(xGun)->origin - at);
	Ent (h).set (&qfields::angles, QV(OFS_RETURN));
	// setorigin(h, at);
	QBUILTIN(qb::setorigin, h, at);
	// h.velocity = vel;
	Ent (h).set (&qfields::velocity, vel);
	// h.vr_fuellink = xGun;
	Ent (h).set (&qfields::vr_fuellink, Ent (xGun));
	// xGun.vr_fuellink = h;
	Ent (xGun).set (&qfields::vr_fuellink, Ent (h));
	// h.vr_prop_mass = max(0.2, cvar_hget(cvarh_vr_flail_mass));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flail_mass);
	F(OFS_RETURN) = qbi::max_(0.200000003f, F(OFS_RETURN));
	Ent (h).set (&qfields::vr_prop_mass, F(OFS_RETURN));
	// h.touch = SUB_Null;
	Ent (h).set (&qfields::touch, G->SUB_Null);
	// h.vr_impact = VR_FlailHead_Impact;
	Ent (h).set (&qfields::vr_impact, G->VR_FlailHead_Impact);
	// h.throwhit = QVR_THROWHIT_HIT; // (not thrown yet: QVR_THROWHIT_NEVER_HIT, 0, is a throw in flight)
	Ent (h).set (&qfields::throwhit, G->TRUE_);
	// if(h.vr_flailhead_grace && (xFrom.flags & FL_CLIENT))
	t0 = E(h)->vr_flailhead_grace;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(xFrom)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// h.carry_letgo = xFrom; // (his: the flung hit's attacker, and spared as it leaves the hand: VR_Prop_Flung)
		Ent (h).set (&qfields::carry_letgo, Ent (xFrom));
		// h.carry_letgo_time = time;
		Ent (h).set (&qfields::carry_letgo_time, G->time);
	}
	// h.handtouch = SUB_Null; // (nothing to take: a hand carries it, VR_Carry_Setup)
	Ent (h).set (&qfields::handtouch, G->SUB_Null);
	// VR_Carry_Setup(h);
	qc::VR_Carry_Setup(h);
	// h.think = VR_FlailHead_Think;
	Ent (h).set (&qfields::think, G->VR_FlailHead_Think);
	// h.nextthink = time + 0.01;
	Ent (h).set (&qfields::nextthink, G->time + 0.00999999978f);
	// vr_flailhead_made++;
	G->vr_flailhead_made = G->vr_flailhead_made + 1.0f;
	// if(cvar_hget(cvarh_developer))
	t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("admelee: a flail's head made at %v, %.1f from its handle (%s)\n", at, vlen(at - xGun.origin),
		F(OFS_RETURN) = qbi::vlen(at - E(xGun)->origin);
		// h.vr_flailhead_grace ? "the hand's" : "beside it"));
		t1 = F(OFS_RETURN);
		if (E(h)->vr_flailhead_grace != 0.0f)
		{
			ternary_77512 = QSTR(70822, "the hand's");
		}
		else
		{
			ternary_77512 = QSTR(70620, "beside it");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70821, "admelee: a flail's head made at %v, %.1f from its handle (%s..."), at, t1, ternary_77512));
	}
	// };
}

// vr_ad_melee.qc:459
void VR_FlailHead_Taken (int xGun, int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Taken, 2);
	int h;
	// entity h = VR_FlailHead_Of(xGun);
	h = qc::VR_FlailHead_Of(xGun);
	// if(!h)
	if (!h)
	{
		// return;
		return;
	}
	// if(xPlayer.flags & FL_CLIENT)
	if ((float)((int)E(xPlayer)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if(xHand == cVR_MainHand)
		if (xHand == G->TRUE_)
		{
			// xPlayer.vr_flail_head = h.origin;
			Ent (xPlayer).set (&qfields::vr_flail_head, E(h)->origin);
			// xPlayer.vr_flail_headvel = h.velocity;
			Ent (xPlayer).set (&qfields::vr_flail_headvel, E(h)->velocity);
			// xPlayer.vr_flail_taken = time;
			Ent (xPlayer).set (&qfields::vr_flail_taken, G->time);
			// else
			// xPlayer.vr_flail_offhead = h.origin;
		}
		else
		{
			Ent (xPlayer).set (&qfields::vr_flail_offhead, E(h)->origin);
			// xPlayer.vr_flail_offheadvel = h.velocity;
			Ent (xPlayer).set (&qfields::vr_flail_offheadvel, E(h)->velocity);
			// xPlayer.vr_flail_offtaken = time;
			Ent (xPlayer).set (&qfields::vr_flail_offtaken, G->time);
			// vr_flailhead_taken++;
		}
		G->vr_flailhead_taken = G->vr_flailhead_taken + 1.0f;
	}
	// xGun.vr_fuellink = world;
	Ent (xGun).set (&qfields::vr_fuellink, G->world);
	// remove(h);
	QBUILTIN(qb::remove, h);
	// };
}

// vr_ad_melee.qc:486
void VR_FlailHead_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Frame, 2);
	float t1 = F(86836); // (read before written on a path: the VM's slot)
	float t0;
	int w;
	// if(time < vr_flailhead_next)
	if (G->time < G->vr_flailhead_next)
	{
		// return;
		return;
	}
	// vr_flailhead_next = time + 0.5;
	G->vr_flailhead_next = G->time + 0.5f;
	// if(!cvar_hget(cvarh_vr_flail_world) || !cvar_hget(cvarh_vr_ad_mounted))
	t0 = !qbi::cvar_hget(G->cvarh_vr_flail_world);
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_ad_mounted);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// for(entity w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
	w = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!w) break;
		// if(VR_FlailHead_IsFlail(w) && !VR_FlailHead_Of(w))
		t0 = qc::VR_FlailHead_IsFlail(w);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = QCPP_ENOT(qc::VR_FlailHead_Of(w));
		}
		if (t0 && t1)
		{
			// VR_FlailHead_Attach(w, world);
			qc::VR_FlailHead_Attach(w, G->world.ofs ());
		}
		// }
		w = QBUILTINI(qb::find, w, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// };
}

// vr_ad_melee.qc:516
void VR_ADMelee_Report (int xWhat, float xOk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Report, 2);
	int ternary;
	// bprint(sprintf("admelee: %s: %s\n", xWhat, xOk ? "PASS" : "FAIL"));
	if (xOk != 0.0f)
	{
		ternary = QSTR(53506, "PASS");
	}
	else
	{
		ternary = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70823, "admelee: %s: %s\n"), xWhat, ternary));
	// vr_admelee_ok = (vr_admelee_ok && xOk);
	G->vr_admelee_ok = G->vr_admelee_ok && xOk;
	// };
}

// vr_ad_melee.qc:523
void VR_ADMelee_Take (int p, int w, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Take, 6);
	float catching;
	int was, wasOther;
	// VRGiveEntWeapon(p, xHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(p, xHand, 0.0f, 0.0f, 0.0f);
	// entity was = self;
	was = G->self.ofs ();
	// entity wasOther = other;
	wasOther = G->other.ofs ();
	// p.touchinghand = xHand;
	Ent (p).set (&qfields::touchinghand, xHand);
	// w.handtouch_hand = xHand;
	Ent (w).set (&qfields::handtouch_hand, xHand);
	// w.handtouch_ent = p;
	Ent (w).set (&qfields::handtouch_ent, Ent (p));
	// other = p;
	G->other = Ent (p);
	// self = w;
	G->self = Ent (w);
	// float catching = forcegrabCatching;
	catching = G->forcegrabCatching;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = G->TRUE_;
	// w.handtouch();
	QCALLD(E(w)->handtouch);
	// forcegrabCatching = catching;
	G->forcegrabCatching = catching;
	// self = was;
	G->self = Ent (was);
	// other = wasOther;
	G->other = Ent (wasOther);
	// };
}

// vr_ad_melee.qc:542
void VR_ADMelee_Hand (int p, float xHand, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Hand, 2);
	int w;
	// entity w = CreateThrownWeapon(p, WID_SWORD, xFlags, WeaponInst_New(0), p.origin, p.angles, '0 0 0', '0 0 0',
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	// 0);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = 0.0f;
	w = QCALLI(qc::CreateThrownWeapon, p, 13.0f, xFlags, F(OFS_RETURN), E(p)->origin, E(p)->angles, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// if(w != world)
	if (w != G->world.ofs ())
	{
		// VR_ADMelee_Take(p, w, xHand);
		qc::VR_ADMelee_Take(p, w, xHand);
	}
	// };
}

// vr_ad_melee.qc:555
float VR_ADMelee_Blow (int p, float xHand, float xBoth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Blow, 7);
	float bits, ternary;
	int t, was, b;
	// entity t = vr_adgun_test_target;
	t = G->vr_adgun_test_target.ofs ();
	// t.health = 100000;
	Ent (t).set (&qfields::health, 100000.0f);
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow(xHand);
	// makevectors(p.v_angle);
	QBUILTIN(qb::makevectors, E(p)->v_angle);
	// b.mh_c_ent = t;
	Ent (b).set (&qfields::mh_c_ent, Ent (t));
	// b.mh_c_pos = t.origin + '0 0 16';
	Ent (b).set (&qfields::mh_c_pos, E(t)->origin + glm::vec3(0.0f, 0.0f, 16.0f));
	// b.mh_c_dir = v_forward;
	Ent (b).set (&qfields::mh_c_dir, G->v_forward);
	// b.mh_c_normal = -v_forward;
	Ent (b).set (&qfields::mh_c_normal, glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward);
	// b.mh_strength = 1;
	Ent (b).set (&qfields::mh_strength, 1.0f);
	// b.mh_counter = 0;
	Ent (b).set (&qfields::mh_counter, 0.0f);
	// float bits = p.vrbits0;
	bits = E(p)->vrbits0;
	// p.vrbits0 = xBoth ? (p.vrbits0 | QVR_VRBITS0_2H_AIMING) : (p.vrbits0 - (p.vrbits0 & QVR_VRBITS0_2H_AIMING));
	if (xBoth != 0.0f)
	{
		ternary = (float)((int)E(p)->vrbits0 | (int)G->FL_MONSTER_);
	}
	else
	{
		ternary = E(p)->vrbits0 - (float)((int)E(p)->vrbits0 & (int)G->FL_MONSTER_);
	}
	Ent (p).set (&qfields::vrbits0, ternary);
	// VRSetMeleeHitSoundPlayed(xHand, FALSE);
	qc::VRSetMeleeHitSoundPlayed(xHand, G->cVR_OffHand);
	// vr_melee_blunt = VR_ADMelee_Blunt(VR_ADMelee_Kind(VRGetEntWeaponFlags(p, xHand))); // (as client.qc's blow)
	G->vr_melee_blunt = qc::VR_ADMelee_Blunt(qc::VR_ADMelee_Kind((E(p)->weaponflags * (xHand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (xHand == G->cVR_OffHand))));
	// W_SwordMelee(xHand);
	qc::W_SwordMelee(xHand);
	// vr_melee_blunt = FALSE;
	G->vr_melee_blunt = G->cVR_OffHand;
	// p.vrbits0 = bits;
	Ent (p).set (&qfields::vrbits0, bits);
	// b.mh_c_ent = world;
	Ent (b).set (&qfields::mh_c_ent, G->world);
	// b.mh_c_pos = '0 0 0';
	Ent (b).set (&qfields::mh_c_pos, glm::vec3(0.0f, 0.0f, 0.0f));
	// self = was;
	G->self = Ent (was);
	// return 100000 - t.health;
	return 100000.0f - E(t)->health;
}

// vr_ad_melee.qc:583
void VR_ADMelee_Hold (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Hold, 19);
	int was, ternary;
	glm::vec3 d, v6;
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// vector d = VRGetMuzzlePos(xHand) - VRGetHandPos(xHand);
	v6 = (E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand));
	d = v6 - ((E(G->self)->handpos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(xHand == G->cVR_OffHand)));
	// makevectors(VRGetWeaponFireRot(xHand));
	QBUILTIN(qb::makevectors, qc::VRGetWeaponFireRot(xHand));
	// self = was;
	G->self = Ent (was);
	// (xHand == cVR_OffHand ? p.weaponmodel2 : p.weaponmodel), vlen(d), d * v_forward, d * v_right, d * v_up));
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(p)->weaponmodel2.id ();
	}
	else
	{
		ternary = E(p)->weaponmodel.id ();
	}
	F(OFS_RETURN) = qbi::vlen(d);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70824, "admelee: hold (hand %g, %s): tip %.1f from the hand (%.1f ah..."), xHand, ternary, F(OFS_RETURN), qdot(d, G->v_forward), qdot(d, G->v_right), qdot(d, G->v_up)));
	// };
}

// vr_ad_melee.qc:594
float VR_ADMelee_ClassOf (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_ClassOf, 2);
	// if(xKind == VR_ADMELEE_FURY)    { return ad_CT_MONDFURY; }
	if (xKind == G->TRUE_)
	{
		return G->ad_CT_MONDFURY;
	}
	// if(xKind == VR_ADMELEE_DKNIGHT) { return ad_CT_MONDKNIGHT; }
	if (xKind == G->VR_ATT_DAGGER_)
	{
		return G->ad_CT_MONDKNIGHT;
	}
	// if(xKind == VR_ADMELEE_ZKNIGHT) { return ad_CT_MONZOMBIEK; }
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return G->ad_CT_MONZOMBIEK;
	}
	// if(xKind == VR_ADMELEE_DGUARD)  { return ad_CT_MONDGUARD; }
	if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return G->VR_LEAN_RANGE_;
	}
	// if(xKind == VR_ADMELEE_HAMMER)  { return ad_CT_MONHOGREHAM; }
	if (xKind == G->AID_LAVA_NAILS_)
	{
		return G->ad_CT_MONHOGREHAM;
	}
	// if(xKind == VR_ADMELEE_PHANTOM) { return -1; } // (Rogue's: found by its classname, monster_sword)
	if (xKind == G->AID_PLASMA_)
	{
		return -1.0f;
	}
	// if(xKind == VR_ADMELEE_DPRINCE) { return ad_CT_MONDPRINCE; }
	if (xKind == G->FL_CLIENT_)
	{
		return G->ad_CT_MONDPRINCE;
	}
	// if(xKind == VR_ADMELEE_JUSTICE) { return ad_CT_MONJUSTICE; }
	if (xKind == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return G->ad_CT_MONJUSTICE;
	}
	// if(xKind == VR_ADMELEE_JUDGE)   { return ad_CT_MONJUDGE; }
	if (xKind == G->MOVETYPE_BOUNCE_)
	{
		return G->ad_CT_MONJUDGE;
	}
	// if(xKind == VR_ADMELEE_FLAIL)   { return ad_CT_MONDSERG; }
	if (xKind == G->IID_WETSUIT_)
	{
		return G->ad_CT_MONDSERG;
	}
	// return ad_CT_MONHOGREMAC;
	return G->VR_RT_GIVEUP_;
}

// vr_ad_melee.qc:610
void VR_ADMelee_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Finish, 15);
	float reach, t1;
	int p, was, ternary, t0;
	glm::vec3 v6;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// float reach = vlen(VRGetMuzzlePos(cVR_MainHand) - VRGetHandPos(cVR_MainHand));
	v6 = (E(G->self)->muzzlepos * 1.0f) + (E(G->self)->offmuzzlepos * 0.0f);
	reach = qbi::vlen(v6 - ((E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f)));
	// self = was;
	G->self = Ent (was);
	// VR_ADMelee_Report(sprintf("held a moment on (%s, its tip %.1f from the hand)", p.weaponmodel, reach),
	QBUILTIN(qb::sprintf, QSTR(70825, "held a moment on (%s, its tip %.1f from the hand)"), E(p)->weaponmodel.bits (), reach);
	// p.weaponmodel == WeaponIdToModel(WID_SWORD, vr_admelee_flags) && reach > 15);
	t0 = E(p)->weaponmodel.id ();
	t1 = F(OFS_RETURN);
	t0 = QI(QCPP_SEQ(t0, qc::WeaponIdToModel(13.0f, G->vr_admelee_flags)));
	qc::VR_ADMelee_Report(QI(t1), float(QF(t0) && (reach > 15.0f)));
	// VR_ADMelee_Hold(p, cVR_MainHand);
	qc::VR_ADMelee_Hold(p, G->TRUE_);
	// if(VR_ADMelee_Kind(vr_admelee_flags) == VR_ADMELEE_FURY)
	F(OFS_RETURN) = qc::VR_ADMelee_Kind(G->vr_admelee_flags);
	if (F(OFS_RETURN) == G->TRUE_)
	{
		// VR_ADMelee_Hold(p, cVR_OffHand);
		qc::VR_ADMelee_Hold(p, G->cVR_OffHand);
	}
	// cvar_set("vr_weapon_grip_mode", ftos(vr_admelee_grip));
	QBUILTIN(qb::ftos, G->vr_admelee_grip);
	QBUILTIN(qb::cvar_set, QSTR(53387, "vr_weapon_grip_mode"), F(OFS_RETURN));
	// bprint(sprintf("admelee: %s test %s\n", WeaponNameOf(WID_SWORD, vr_admelee_flags), vr_admelee_ok ? "PASS" : "FAIL"));
	I(OFS_RETURN) = qc::WeaponNameOf(13.0f, G->vr_admelee_flags);
	t1 = F(OFS_RETURN);
	if (G->vr_admelee_ok != 0.0f)
	{
		ternary = QSTR(53506, "PASS");
	}
	else
	{
		ternary = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70826, "admelee: %s test %s\n"), t1, ternary));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_ad_melee.qc:629
void VR_ADMelee_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Think, 3);
	float t1 = F(77525); // (read before written on a path: the VM's slot)
	float t2 = F(77526); // (read before written on a path: the VM's slot)
	float t10 = F(77534); // (read before written on a path: the VM's slot)
	float k, want, ternary, n, ternary_77513, thing, ternary_77518, one, two, share, ternary_77522, off, t0, t5, t7, t8, t11, t13, t16, t20, t24, t27;
	int t3 = I(77527); // (read before written on a path: the VM's slot)
	int t25 = I(77549); // (read before written on a path: the VM's slot)
	int t28 = I(86908); // (read before written on a path: the VM's slot)
	int p, m, e, ternary_77505, ternary_77506, ternary_77507, w1, w2, t, ternary_77512, ternary_77514, ternary_77516, ternary_77517, t17, t21;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// float k = VR_ADMelee_Kind(vr_admelee_flags);
	k = qc::VR_ADMelee_Kind(G->vr_admelee_flags);
	// float want = k == VR_ADMELEE_FURY ? 2 : 1;
	if (k == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	want = ternary;
	// if(vr_admelee_step == 0)
	if (G->vr_admelee_step == 0.0f)
	{
		// entity m = world;
		m = G->world.ofs ();
		// for(entity e = nextent(world); e; e = nextent(e))
		e = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if((vr_admelee_class < 0 ? e.classname == "monster_sword" : e.ad_classtype == vr_admelee_class) && e.health > 0 &&
			if (G->vr_admelee_class < 0.0f)
			{
				t0 = E(e)->classname.bits ();
				ternary_77505 = QI(QCPP_SEQ(QI(t0), QSTR(53775, "monster_sword")));
			}
			else
			{
				t0 = E(e)->ad_classtype;
				ternary_77505 = QI(t0 == G->vr_admelee_class);
			}
			if (ternary_77505)
			{
				t0 = E(e)->health > 0.0f;
			}
			t0 = QF(ternary_77505) && t0;
			if (QI(t0))
			{
				// (!m || vlen(e.origin - p.origin) < vlen(m.origin - p.origin)))
				t1 = QCPP_ENOT(m);
				if (!QI(t1))
				{
					t2 = qbi::vlen(E(e)->origin - E(p)->origin);
					t2 = t2 < qbi::vlen(E(m)->origin - E(p)->origin);
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				// m = e;
				m = e;
			}
			// }
			e = QBUILTINI(qb::nextent, e);
		}
		// VR_ADMelee_Report(sprintf("a living %s near you", m ? m.classname : "monster"), m != world);
		if (m)
		{
			ternary_77506 = E(m)->classname.id ();
		}
		else
		{
			ternary_77506 = QSTR(55539, "monster");
		}
		QBUILTIN(qb::sprintf, QSTR(70827, "a living %s near you"), ternary_77506);
		qc::VR_ADMelee_Report(QI(F(OFS_RETURN)), float(m != G->world.ofs ()));
		// if(!m)
		if (!m)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			return;
		}
		// vr_admelee_count = vr_admelee_dropped;
		G->vr_admelee_count = G->vr_admelee_dropped;
		// T_Damage(m, p, p, m.health + 5);
		qc::T_Damage(m, p, p, E(m)->health + 5.0f);
		// VR_ADMelee_Report(sprintf("killed (health %g); dropped %g", m.health, vr_admelee_dropped - vr_admelee_count),
		QBUILTIN(qb::sprintf, QSTR(70828, "killed (health %g); dropped %g"), E(m)->health, G->vr_admelee_dropped - G->vr_admelee_count);
		// m.health <= 0 && vr_admelee_dropped - vr_admelee_count == want);
		t0 = E(m)->health <= 0.0f;
		t1 = F(OFS_RETURN);
		if (QI(t0))
		{
			t2 = (G->vr_admelee_dropped - G->vr_admelee_count) == want;
		}
		qc::VR_ADMelee_Report(QI(t1), float(t0 && t2));
		// VR_ADMelee_Report(sprintf("AD's gibs throw none (gib1 '%s', gib2 '%s')", m.ad_gib1mdl, m.ad_gib2mdl),
		QBUILTIN(qb::sprintf, QSTR(70829, "AD's gibs throw none (gib1 '%s', gib2 '%s')"), E(m)->ad_gib1mdl.bits (), E(m)->ad_gib2mdl.bits ());
		// (vr_admelee_class == ad_CT_MONDLORD) ? (m.ad_gib2mdl == ad_string_null) :
		t1 = F(OFS_RETURN);
		if (G->vr_admelee_class == G->ad_CT_MONDLORD)
		{
			ternary_77507 = QI(QCPP_SEQ(E(m)->ad_gib2mdl, G->ad_string_null));
			// (m.ad_gib1mdl == ad_string_null && (want == 1 || m.ad_gib2mdl == ad_string_null)));
		}
		else
		{
			t0 = QCPP_SEQ(E(m)->ad_gib1mdl, G->ad_string_null);
			if (QI(t0))
			{
				t2 = want == 1.0f;
				if (!QI(t2))
				{
					t3 = QI(QCPP_SEQ(E(m)->ad_gib2mdl, G->ad_string_null));
				}
				t2 = t2 || QF(t3);
			}
			ternary_77507 = QI(t0 && t2);
		}
		qc::VR_ADMelee_Report(QI(t1), QF(ternary_77507));
		// if(k == VR_ADMELEE_PHANTOM)
		if (k == G->AID_PLASMA_)
		{
			// VR_ADMelee_Report(sprintf("its body gone (model index %g)", m.modelindex), m.modelindex == 0);
			QBUILTIN(qb::sprintf, QSTR(70830, "its body gone (model index %g)"), E(m)->modelindex);
			qc::VR_ADMelee_Report(QI(F(OFS_RETURN)), float(E(m)->modelindex == 0.0f));
		}
		// vr_admelee_step = 1;
		G->vr_admelee_step = 1.0f;
		// self.nextthink = time + 1.5; // (the drop lands)
		game::self ().set (&qfields::nextthink, G->time + 1.5f);
		// return;
		return;
	}
	// entity w1 = world;
	w1 = G->world.ofs ();
	// entity w2 = world;
	w2 = G->world.ofs ();
	// float n = 0;
	n = 0.0f;
	// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
	t = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// if(t.weapon == WID_SWORD && t.weaponflags == vr_admelee_flags)
		t0 = E(t)->weapon == 13.0f;
		if (QI(t0))
		{
			t1 = E(t)->weaponflags == G->vr_admelee_flags;
		}
		if (t0 && t1)
		{
			// n++;
			n = n + 1.0f;
			// w2 = w1;
			w2 = w1;
			// w1 = t;
			w1 = t;
		}
		// }
		t = QBUILTINI(qb::find, t, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// VR_ADMelee_Report(sprintf("its %s lying (%g, %s, model index %g, named %s)", WeaponNameOf(WID_SWORD, vr_admelee_flags), n,
	// w1 ? w1.model : "none", w1 ? w1.modelindex : 0, w1 ? w1.netname : "-"), n >= want && w1.modelindex > 0 &&
	t0 = QF(qc::WeaponNameOf(13.0f, G->vr_admelee_flags));
	if (w1)
	{
		ternary_77512 = E(w1)->model.id ();
	}
	else
	{
		ternary_77512 = QSTR(53498, "none");
	}
	if (w1)
	{
		ternary_77513 = E(w1)->modelindex;
	}
	else
	{
		ternary_77513 = 0.0f;
	}
	if (w1)
	{
		ternary_77514 = E(w1)->netname.id ();
	}
	else
	{
		ternary_77514 = QSTR(58150, "-");
	}
	QBUILTIN(qb::sprintf, QSTR(70831, "its %s lying (%g, %s, model index %g, named %s)"), t0, n, ternary_77512, ternary_77513, ternary_77514);
	t0 = n >= want;
	t1 = F(OFS_RETURN);
	if (QI(t0))
	{
		t2 = E(w1)->modelindex > 0.0f;
	}
	t0 = t0 && t2;
	if (QI(t0))
	{
		// w1.model == WeaponIdToModel(WID_SWORD, vr_admelee_flags) && w1.netname == WeaponNameOf(WID_SWORD, vr_admelee_flags));
		t2 = E(w1)->model.bits ();
		t2 = QCPP_SEQ(QI(t2), qc::WeaponIdToModel(13.0f, G->vr_admelee_flags));
	}
	t0 = t0 && t2;
	if (QI(t0))
	{
		t2 = E(w1)->netname.bits ();
		t2 = QCPP_SEQ(QI(t2), qc::WeaponNameOf(13.0f, G->vr_admelee_flags));
	}
	qc::VR_ADMelee_Report(QI(t1), float(t0 && t2));
	// if(!w1)
	if (!w1)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// VRSetHandEmpty(p, cVR_OffHand);
	qc::VRSetHandEmpty(p, G->cVR_OffHand);
	// VR_ADMelee_Take(p, w1, cVR_MainHand);
	qc::VR_ADMelee_Take(p, w1, G->TRUE_);
	// VR_ADMelee_Report(sprintf("taken into the main hand (weapon %g, kind %g, model %s)", VRGetEntWeapon(p, cVR_MainHand),
	t0 = E(p)->weapon;
	t3 = QI(t0 + (E(p)->weapon2 * 0.0f));
	// VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_MainHand)), p.weaponmodel),
	t2 = E(p)->weaponflags;
	F(OFS_RETURN) = qc::VR_ADMelee_Kind(t2 + (E(p)->weaponflags2 * 0.0f));
	// VRGetEntWeapon(p, cVR_MainHand) == WID_SWORD &&
	t3 = QI(QBUILTINF(qb::sprintf, QSTR(70832, "taken into the main hand (weapon %g, kind %g, model %s)"), t3, F(OFS_RETURN), E(p)->weaponmodel.bits ()));
	t5 = E(p)->weapon;
	t7 = (t5 + (E(p)->weapon2 * 0.0f)) == 13.0f;
	if (QI(t7))
	{
		// (VRGetEntWeaponFlags(p, cVR_MainHand) & (QVR_WPNFLAG_SWORD_KIND | QVR_WPNFLAG_USE_SECONDARY_AMMO)) == vr_admelee_flags);
		t8 = E(p)->weaponflags;
		t10 = (float)((int)(t8 + (E(p)->weaponflags2 * 0.0f)) & (int)3841.0f) == G->vr_admelee_flags;
	}
	qc::VR_ADMelee_Report(t3, float(t7 && t10));
	// float thing = VR_Melee_Thing(p, cVR_MainHand);
	thing = qc::VR_Melee_Thing(p, G->TRUE_);
	// if(VR_ADMelee_Flail(k))
	t3 = QI(qc::VR_ADMelee_Flail(k) != 0.0f);
	if (t3)
	{
		// VR_ADMelee_Report(sprintf("its handle strikes nothing (thing %g)", thing), thing == VR_MTHING_NONE);
		QBUILTIN(qb::sprintf, QSTR(70834, "its handle strikes nothing (thing %g)"), thing);
		qc::VR_ADMelee_Report(QI(F(OFS_RETURN)), float(thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// VR_ADMelee_Report(sprintf("no holster takes it (%g)", WeaponIdToHolsterable(WID_SWORD, vr_admelee_flags)),
		F(OFS_RETURN) = qc::WeaponIdToHolsterable(13.0f, G->vr_admelee_flags);
		QBUILTIN(qb::sprintf, QSTR(70835, "no holster takes it (%g)"), F(OFS_RETURN));
		// !WeaponIdToHolsterable(WID_SWORD, vr_admelee_flags));
		t3 = QI(F(OFS_RETURN));
		t7 = !qc::WeaponIdToHolsterable(13.0f, G->vr_admelee_flags);
		qc::VR_ADMelee_Report(t3, t7);
		// bprint(sprintf("admelee: %s test %s\n", WeaponNameOf(WID_SWORD, vr_admelee_flags), vr_admelee_ok ? "PASS" : "FAIL"));
		I(OFS_RETURN) = qc::WeaponNameOf(13.0f, G->vr_admelee_flags);
		t7 = F(OFS_RETURN);
		if (G->vr_admelee_ok != 0.0f)
		{
			ternary_77516 = QSTR(53506, "PASS");
		}
		else
		{
			ternary_77516 = QSTR(53507, "FAIL");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70826, "admelee: %s test %s\n"), t7, ternary_77516));
		// cvar_set("vr_weapon_grip_mode", ftos(vr_admelee_grip));
		QBUILTIN(qb::ftos, G->vr_admelee_grip);
		QBUILTIN(qb::cvar_set, QSTR(53387, "vr_weapon_grip_mode"), F(OFS_RETURN));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// VR_ADMelee_Report(sprintf("strikes as %s", thing == VR_MTHING_AXE ? "a head (blunt)" : "a sword"),
	if (thing == G->VR_ATT_DAGGER_)
	{
		ternary_77517 = QSTR(70837, "a head (blunt)");
	}
	else
	{
		ternary_77517 = QSTR(59445, "a sword");
	}
	QBUILTIN(qb::sprintf, QSTR(70836, "strikes as %s"), ternary_77517);
	// thing == (VR_ADMelee_Blunt(k) ? VR_MTHING_AXE : VR_MTHING_SWORD));
	t3 = QI(F(OFS_RETURN));
	t7 = qc::VR_ADMelee_Blunt(k) != 0.0f;
	if (QI(t7))
	{
		ternary_77518 = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary_77518 = G->TRUE_;
	}
	qc::VR_ADMelee_Report(t3, float(thing == ternary_77518));
	// VR_ADMelee_Report(sprintf("holsterable %g, very heavy %g", VR_ADMelee_Holsterable(k), VR_ADMelee_VeryHeavy(p, cVR_MainHand)),
	F(OFS_RETURN) = qc::VR_ADMelee_Holsterable(k);
	t3 = QI(F(OFS_RETURN));
	F(OFS_RETURN) = qc::VR_ADMelee_VeryHeavy(p, G->TRUE_);
	QBUILTIN(qb::sprintf, QSTR(70838, "holsterable %g, very heavy %g"), t3, F(OFS_RETURN));
	// VR_ADMelee_VeryHeavy(p, cVR_MainHand) == VR_ADMelee_Heavy(k));
	t3 = QI(F(OFS_RETURN));
	F(OFS_RETURN) = qc::VR_ADMelee_VeryHeavy(p, G->TRUE_);
	t7 = F(OFS_RETURN);
	t7 = t7 == qc::VR_ADMelee_Heavy(k);
	qc::VR_ADMelee_Report(t3, t7);
#ifdef QVR_TESTS
	// VR_ADGun_TestPlace(p, 32);
	qc::VR_ADGun_TestPlace(p, 32.0f);
#endif
	// float one = VR_ADMelee_Blow(p, cVR_MainHand, FALSE);
	one = qc::VR_ADMelee_Blow(p, G->TRUE_, G->cVR_OffHand);
	// float two = VR_ADMelee_Blow(p, cVR_MainHand, TRUE);
	two = qc::VR_ADMelee_Blow(p, G->TRUE_, G->TRUE_);
	// if(VR_ADMelee_Heavy(k))
	t3 = QI(qc::VR_ADMelee_Heavy(k) != 0.0f);
	if (t3)
	{
		// float share = cvar_hget(cvarh_vr_admelee_heavy_1h);
		share = qbi::cvar_hget(G->cvarh_vr_admelee_heavy_1h);
		// two > 0 ? one / two : 0, share), two > 0 && fabs(one / two - share) < 0.02);
		if (two > 0.0f)
		{
			ternary_77522 = one / two;
		}
		else
		{
			ternary_77522 = 0.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(70839, "one hand %.1f, two hands %.1f (one hand's share %.2f, set %...."), one, two, ternary_77522, share);
		t3 = QI(two > 0.0f);
		t7 = F(OFS_RETURN);
		if (t3)
		{
			t10 = qbi::fabs((one / two) - share) < 0.0199999996f;
		}
		qc::VR_ADMelee_Report(QI(t7), float(QF(t3) && t10));
		// else
		// VR_ADMelee_Report(sprintf("one hand %.1f, two hands %.1f (a sword: the same)", one, two), one > 0 && one == two);
	}
	else
	{
		QBUILTIN(qb::sprintf, QSTR(70840, "one hand %.1f, two hands %.1f (a sword: the same)"), one, two);
		qc::VR_ADMelee_Report(QI(F(OFS_RETURN)), float((one > 0.0f) && (one == two)));
		// if(k == VR_ADMELEE_FURY)
	}
	if (k == G->TRUE_)
	{
		// VR_ADMelee_Report("its second sword lying", w2 != world);
		qc::VR_ADMelee_Report(QSTR(70841, "its second sword lying"), float(w2 != G->world.ofs ()));
		// if(w2)
		if (w2)
		{
			// VR_ADMelee_Take(p, w2, cVR_OffHand);
			qc::VR_ADMelee_Take(p, w2, G->cVR_OffHand);
			// VR_ADMelee_Report(sprintf("dual-wielded (main %g kind %g, off %g kind %g)", VRGetEntWeapon(p, cVR_MainHand),
			t3 = QI(E(p)->weapon);
			t11 = QF(t3) + (E(p)->weapon2 * 0.0f);
			// VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_MainHand)), VRGetEntWeapon(p, cVR_OffHand),
			t10 = E(p)->weaponflags;
			t13 = qc::VR_ADMelee_Kind(t10 + (E(p)->weaponflags2 * 0.0f));
			t16 = E(p)->weapon2;
			t17 = QI((E(p)->weapon * 0.0f) + t16);
			// VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_OffHand))),
			t20 = E(p)->weaponflags2;
			F(OFS_RETURN) = qc::VR_ADMelee_Kind((E(p)->weaponflags * 0.0f) + t20);
			// VRGetEntWeapon(p, cVR_MainHand) == WID_SWORD && VRGetEntWeapon(p, cVR_OffHand) == WID_SWORD &&
			t11 = QBUILTINF(qb::sprintf, QSTR(70842, "dual-wielded (main %g kind %g, off %g kind %g)"), t11, t13, t17, F(OFS_RETURN));
			t13 = E(p)->weapon;
			t21 = QI((t13 + (E(p)->weapon2 * 0.0f)) == 13.0f);
			if (t21)
			{
				t24 = E(p)->weapon2;
				t25 = QI(((E(p)->weapon * 0.0f) + t24) == 13.0f);
			}
			t21 = QI(QF(t21) && QF(t25));
			if (t21)
			{
				// VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_OffHand)) == k);
				t27 = E(p)->weaponflags2;
				t28 = QI(qc::VR_ADMelee_Kind((E(p)->weaponflags * 0.0f) + t27) == k);
			}
			qc::VR_ADMelee_Report(QI(t11), float(QF(t21) && QF(t28)));
			// float off = VR_ADMelee_Blow(p, cVR_OffHand, FALSE);
			off = qc::VR_ADMelee_Blow(p, G->cVR_OffHand, G->cVR_OffHand);
			// VR_ADMelee_Report(sprintf("the off hand's blow %.1f", off), off > 0);
			QBUILTIN(qb::sprintf, QSTR(70843, "the off hand's blow %.1f"), off);
			qc::VR_ADMelee_Report(QI(F(OFS_RETURN)), float(off > 0.0f));
		}
		// remove(vr_adgun_test_target);
	}
	QBUILTIN(qb::remove, G->vr_adgun_test_target);
	// vr_adgun_test_target = world;
	G->vr_adgun_test_target = G->world;
	// self.think = VR_ADMelee_Finish;
	game::self ().set (&qfields::think, G->VR_ADMelee_Finish);
	// self.nextthink = time + 0.3; // (the hands' new weapons placed: their tips)
	game::self ().set (&qfields::nextthink, G->time + 0.300000012f);
	// };
}

// vr_ad_melee.qc:744
float VR_ADMelee_Carried (int xWhere, float wid, float xFlags, int xModel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Carried, 2);
	float k, ternary, ok, t0;
	int ternary_77506;
	// float k = wid == WID_SWORD ? VR_ADMelee_Kind(xFlags) : 0;
	if (wid == 13.0f)
	{
		t0 = qc::VR_ADMelee_Kind(xFlags);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	k = ternary;
	// float ok = k > 0 && xModel == VR_ADMelee_Model(k);
	ok = k > 0.0f && QCPP_SEQ(xModel, qc::VR_ADMelee_Model(k));
	// bprint(sprintf("admelee: %s: weapon %g, kind %g, model %s%s\n", xWhere, wid, k, xModel, ok ? " (its own)" : ""));
	if (ok != 0.0f)
	{
		ternary_77506 = QSTR(70845, " (its own)");
	}
	else
	{
		ternary_77506 = QSTR(53425, "");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70844, "admelee: %s: weapon %g, kind %g, model %s%s\n"), xWhere, wid, k, xModel, ternary_77506));
	// return ok;
	return ok;
}

// vr_ad_melee.qc:756
void VR_ADMelee_TakeNearest (int p, float xKeep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_TakeNearest, 4);
	float t1 = F(77513); // (read before written on a path: the VM's slot)
	float bestD, flags, ok, hs, ternary, kept, t2, t3, t5, t6, t9, t12;
	int t14 = I(86920); // (read before written on a path: the VM's slot)
	int best, e, was, ternary_77510, ternary_77511, t0, t13;
	// entity best = world;
	best = G->world.ofs ();
	// float bestD = 1000;
	bestD = 1000.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.classname == "thrown_weapon" && e.weapon == WID_SWORD && VR_ADMelee_Kind(e.weaponflags) > 0 &&
		t0 = QI(QCPP_SEQ(E(e)->classname, QSTR(53762, "thrown_weapon")));
		if (t0)
		{
			t1 = E(e)->weapon == 13.0f;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = qc::VR_ADMelee_Kind(E(e)->weaponflags) > 0.0f;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			// vlen(e.origin - p.origin) < bestD)
			t1 = qbi::vlen(E(e)->origin - E(p)->origin) < bestD;
		}
		if (QF(t0) && t1)
		{
			// best = e;
			best = e;
			// bestD = vlen(e.origin - p.origin);
			bestD = qbi::vlen(E(e)->origin - E(p)->origin);
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// if(!best)
	if (!best)
	{
		// bprint("admelee: no AD melee weapon lying near you: FAIL\n");
		QBUILTIN(qb::bprint, QSTR(70846, "admelee: no AD melee weapon lying near you: FAIL\n"));
		// return;
		return;
	}
	// float flags = best.weaponflags;
	flags = E(best)->weaponflags;
	// float ok = VR_ADMelee_Carried(sprintf("lying (%s)", best.classname), best.weapon, best.weaponflags, best.model);
	QBUILTIN(qb::sprintf, QSTR(70847, "lying (%s)"), E(best)->classname.bits ());
	ok = qc::VR_ADMelee_Carried(QI(F(OFS_RETURN)), E(best)->weapon, E(best)->weaponflags, QI(E(best)->model.bits ()));
	// VR_ADMelee_Take(p, best, cVR_MainHand);
	qc::VR_ADMelee_Take(p, best, G->TRUE_);
	// ok = (VR_ADMelee_Carried("main hand", VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeaponFlags(p, cVR_MainHand),
	t0 = QI(E(p)->weapon);
	t3 = QF(t0) + (E(p)->weapon2 * 0.0f);
	t2 = E(p)->weaponflags;
	// p.weaponmodel) && ok);
	t3 = qc::VR_ADMelee_Carried(QSTR(55897, "main hand"), t3, t2 + (E(p)->weaponflags2 * 0.0f), QI(E(p)->weaponmodel.bits ()));
	ok = t3 && ok;
	// entity was = self;
	was = G->self.ofs ();
	// float hs = xKeep ? QVR_HS_RIGHT_HIP_HOLSTER : QVR_HS_LEFT_HIP_HOLSTER;
	if (xKeep != 0.0f)
	{
		ternary = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	else
	{
		ternary = G->AID_LAVA_NAILS_;
	}
	hs = ternary;
	// self = p;
	G->self = Ent (p);
	// setHolsterWeapon(hs, WID_FIST);
	qc::setHolsterWeapon(hs, 0.0f);
	// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
	I(OFS_RETURN) = qc::WeaponIdToModel(0.0f, 0.0f);
	qc::setHolsterWeaponModel(hs, QI(F(OFS_RETURN)));
	// setHolsterWeaponFlags(hs, 0);
	qc::setHolsterWeaponFlags(hs, 0.0f);
	// VRSetEntHolsterWeaponInst(p, hs, world);
	qc::VRSetEntHolsterWeaponInst(p, hs, G->world.ofs ());
	// VRHolsterHandWeapon(p, cVR_MainHand, hs);
	qc::VRHolsterHandWeapon(p, G->TRUE_, hs);
	// float kept = getHolsterWeaponFlags(hs);
	kept = qc::getHolsterWeaponFlags(hs);
	// self = was;
	G->self = Ent (was);
	// if(xKeep)
	if (xKeep != 0.0f)
	{
		// bprint(sprintf("admelee: %s taken, holstered at the right hip (kind %g): %s\n", WeaponNameOf(WID_SWORD, flags),
		I(OFS_RETURN) = qc::WeaponNameOf(13.0f, flags);
		// VR_ADMelee_Kind(kept), (ok && kept == flags) ? "PASS" : "FAIL"));
		t3 = F(OFS_RETURN);
		t5 = qc::VR_ADMelee_Kind(kept);
		if (ok && (kept == flags))
		{
			ternary_77510 = QSTR(53506, "PASS");
		}
		else
		{
			ternary_77510 = QSTR(53507, "FAIL");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70848, "admelee: %s taken, holstered at the right hip (kind %g): %s\n"), t3, t5, ternary_77510));
		// return;
		return;
	}
	// ok = (VR_ADMelee_Carried("left hip holster", p.holsterweapon2, p.holsterweaponflags2, p.holsterweaponmodel2) && ok);
	t3 = qc::VR_ADMelee_Carried(QSTR(70849, "left hip holster"), E(p)->holsterweapon2, E(p)->holsterweaponflags2, QI(E(p)->holsterweaponmodel2.bits ()));
	ok = t3 && ok;
	// self = p;
	G->self = Ent (p);
	// VRSetHandEmpty(p, cVR_OffHand);
	qc::VRSetHandEmpty(p, G->cVR_OffHand);
	// VRDrawHolsterWeapon(p, cVR_OffHand, QVR_HS_LEFT_HIP_HOLSTER);
	qc::VRDrawHolsterWeapon(p, G->cVR_OffHand, G->AID_LAVA_NAILS_);
	// self = was;
	G->self = Ent (was);
	// ok = (VR_ADMelee_Carried("off hand (drawn)", VRGetEntWeapon(p, cVR_OffHand), VRGetEntWeaponFlags(p, cVR_OffHand),
	t6 = E(p)->weapon2;
	t9 = E(p)->weaponflags2;
	// p.weaponmodel2) && VRGetEntWeaponFlags(p, cVR_OffHand) == flags && ok);
	t13 = QI(qc::VR_ADMelee_Carried(QSTR(70850, "off hand (drawn)"), (E(p)->weapon * 0.0f) + t6, (E(p)->weaponflags * 0.0f) + t9, QI(E(p)->weaponmodel2.bits ())));
	if (QF(t13) != 0.0f)
	{
		t12 = E(p)->weaponflags2;
		t14 = QI(((E(p)->weaponflags * 0.0f) + t12) == flags);
	}
	ok = (QF(t13) && QF(t14)) && ok;
	// bprint(sprintf("admelee: %s taken, holstered, drawn: %s\n", WeaponNameOf(WID_SWORD, flags), ok ? "PASS" : "FAIL"));
	I(OFS_RETURN) = qc::WeaponNameOf(13.0f, flags);
	t14 = QI(F(OFS_RETURN));
	if (ok != 0.0f)
	{
		ternary_77511 = QSTR(53506, "PASS");
	}
	else
	{
		ternary_77511 = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70851, "admelee: %s taken, holstered, drawn: %s\n"), t14, ternary_77511));
	// };
}

// vr_ad_melee.qc:805
void VR_ADMelee_ReportCarried (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_ReportCarried, 6);
	float n;
	// float n = 0;
	n = 0.0f;
	// n = n + VR_ADMelee_Carried("main hand", p.weapon, p.weaponflags, p.weaponmodel);
	n = n + qc::VR_ADMelee_Carried(QSTR(55897, "main hand"), E(p)->weapon, E(p)->weaponflags, QI(E(p)->weaponmodel.bits ()));
	// n = n + VR_ADMelee_Carried("off hand", p.weapon2, p.weaponflags2, p.weaponmodel2);
	n = n + qc::VR_ADMelee_Carried(QSTR(55896, "off hand"), E(p)->weapon2, E(p)->weaponflags2, QI(E(p)->weaponmodel2.bits ()));
	// n = n + VR_ADMelee_Carried("holster 0", p.holsterweapon0, p.holsterweaponflags0, p.holsterweaponmodel0);
	n = n + qc::VR_ADMelee_Carried(QSTR(70852, "holster 0"), E(p)->holsterweapon0, E(p)->holsterweaponflags0, QI(E(p)->holsterweaponmodel0.bits ()));
	// n = n + VR_ADMelee_Carried("holster 1", p.holsterweapon1, p.holsterweaponflags1, p.holsterweaponmodel1);
	n = n + qc::VR_ADMelee_Carried(QSTR(70853, "holster 1"), E(p)->holsterweapon1, E(p)->holsterweaponflags1, QI(E(p)->holsterweaponmodel1.bits ()));
	// n = n + VR_ADMelee_Carried("holster 2", p.holsterweapon2, p.holsterweaponflags2, p.holsterweaponmodel2);
	n = n + qc::VR_ADMelee_Carried(QSTR(70854, "holster 2"), E(p)->holsterweapon2, E(p)->holsterweaponflags2, QI(E(p)->holsterweaponmodel2.bits ()));
	// n = n + VR_ADMelee_Carried("holster 3", p.holsterweapon3, p.holsterweaponflags3, p.holsterweaponmodel3);
	n = n + qc::VR_ADMelee_Carried(QSTR(70855, "holster 3"), E(p)->holsterweapon3, E(p)->holsterweaponflags3, QI(E(p)->holsterweaponmodel3.bits ()));
	// n = n + VR_ADMelee_Carried("holster 4", p.holsterweapon4, p.holsterweaponflags4, p.holsterweaponmodel4);
	n = n + qc::VR_ADMelee_Carried(QSTR(70856, "holster 4"), E(p)->holsterweapon4, E(p)->holsterweaponflags4, QI(E(p)->holsterweaponmodel4.bits ()));
	// n = n + VR_ADMelee_Carried("holster 5", p.holsterweapon5, p.holsterweaponflags5, p.holsterweaponmodel5);
	n = n + qc::VR_ADMelee_Carried(QSTR(70857, "holster 5"), E(p)->holsterweapon5, E(p)->holsterweaponflags5, QI(E(p)->holsterweaponmodel5.bits ()));
	// bprint(sprintf("admelee: carried AD melee weapons on their own models: %g\n", n));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70858, "admelee: carried AD melee weapons on their own models: %g\n"), n));
	// };
}

// vr_ad_melee.qc:825
void VR_ADMelee_CurveTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_CurveTest, 5);
	float ok, kind, bend, most, f, s, ternary, ternary_77526, ternary_77527, curvedOuter, curvedInner, straightOuter, straightInner, i, pass, t0, t2;
	int was, ternary_77561;
	glm::vec3 grip, far_, across, mostAt, at, line, pt, off, d, out, outer, inner, half, c0, l0, v3;
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// bprint(sprintf("admelee curve: main hand %s\n", p.weaponmodel));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70859, "admelee curve: main hand %s\n"), E(p)->weaponmodel.bits ()));
	// float ok = VR_Melee_Line(p, cVR_MainHand, VR_MTHING_SWORD);
	ok = qc::VR_Melee_Line(p, G->TRUE_, G->TRUE_);
	// float kind = VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_MainHand));
	t0 = E(p)->weaponflags;
	kind = qc::VR_ADMelee_Kind(t0 + (E(p)->weaponflags2 * 0.0f));
	// vector grip = vr_mline_grip, far = vr_mline_far;
	grip = G->vr_mline_grip;
	far_ = G->vr_mline_far;
	// float bend = vr_mline_bend;
	bend = G->vr_mline_bend;
	// vector across = normalize(vr_mline_bend_y);
	across = qbi::normalize(G->vr_mline_bend_y);
	// if(!bend)
	if (!QI(bend))
	{
		// makevectors(VRGetEntHandRot(p, cVR_MainHand));
		QBUILTIN(qb::makevectors, (E(p)->handrot * 1.0f) + (E(p)->offhandrot * 0.0f));
		// across = v_right * -1;
		across = G->v_right * -1.0f;
	}
	// float most = 0;
	most = 0.0f;
	// vector mostAt = grip;
	mostAt = grip;
	// for(f = 0.27; f < 1.01; f = f + 0.1)
	f = 0.270000011f;
	for (;;)
	{
		frame.loop (2);
		if (!(f < 1.00999999f)) break;
		// vector at = VR_Melee_At(min(1, f));
		at = qc::VR_Melee_At(qbi::min_(1.0f, f));
		// vector line = grip + (far - grip) * min(1, f);
		v3 = far_ - grip;
		v3 = v3 * qbi::min_(1.0f, f);
		line = grip + v3;
		// if(vlen(at - line) > most)
		t2 = qbi::vlen(at - line) > most;
		if (QI(t2))
		{
			// most = vlen(at - line);
			most = qbi::vlen(at - line);
			// mostAt = at;
			mostAt = at;
		}
		// }
		f = f + 0.100000001f;
	}
	// for(s = 0; s < 4; s++)
	s = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(s < 4.0f)) break;
		// f = s == 0 ? 0.27 : (s == 1 ? 0.57 : (s == 2 ? 0.86 : 1));
		if (s == 0.0f)
		{
			ternary = 0.270000011f;
		}
		else
		{
			if (s == 1.0f)
			{
				ternary_77526 = 0.569999993f;
			}
			else
			{
				if (s == 2.0f)
				{
					ternary_77527 = 0.860000014f;
				}
				else
				{
					ternary_77527 = 1.0f;
				}
				ternary_77526 = ternary_77527;
			}
			ternary = ternary_77526;
		}
		f = ternary;
		// vector pt = VR_Melee_At(f);
		pt = qc::VR_Melee_At(f);
		// vector off = pt - (grip + (far - grip) * f);
		off = pt - (grip + ((far_ - grip) * f));
		// off_y, off_z));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70860, "admelee curve: %.2f at %.2f %.2f %.2f, off its line %.2f %.2..."), f, pt.x, pt.y, pt.z, off.x, off.y, off.z));
		// }
		s = s + 1.0f;
	}
	// vector d = across * 24;
	d = across * 24.0f;
	// vector out = normalize(mostAt - (grip + (far - grip) * ((mostAt - grip) * (far - grip) / max(0.001, (far - grip) * (far - grip)))));
	v3 = far_ - grip;
	t2 = qdot(mostAt - grip, far_ - grip);
	t2 = t2 / qbi::max_(0.00100000005f, qdot(far_ - grip, far_ - grip));
	out = qbi::normalize(mostAt - (grip + (v3 * t2)));
	// vector outer = mostAt + out * 1.5 + d * 0.5;
	outer = (mostAt + (out * 1.5f)) + (d * 0.5f);
	// vector inner = mostAt - out * (most + 1.5) + d * 0.5;
	inner = (mostAt - (out * (most + 1.5f))) + (d * 0.5f);
	// vector half = '1 1 1' * (1 + VR_MELEE_RADIUS);
	half = glm::vec3(4.0f, 4.0f, 4.0f);
	// float curvedOuter = 0, curvedInner = 0, straightOuter = 0, straightInner = 0;
	curvedOuter = 0.0f;
	curvedInner = 0.0f;
	straightOuter = 0.0f;
	straightInner = 0.0f;
	// VR_Melee_Layout(VR_MTHING_SWORD);
	qc::VR_Melee_Layout(G->TRUE_);
	// for(float i = 0; i < vr_mpt_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->vr_mpt_n)) break;
		// if(vr_mpt_kind[i] != VR_MPT_EDGE)
		qc::ArrayGet_vr_mpt_kind(i);
		if (F(OFS_RETURN) != G->cVR_OffHand)
		{
			// continue;
			// vector c0 = VR_Melee_At(vr_mpt_f[i]);
		}
		else
		{
			c0 = qc::VR_Melee_At((qc::ArrayGet_vr_mpt_f(i), F(OFS_RETURN)));
			// vector l0 = grip + (far - grip) * vr_mpt_f[i];
			v3 = far_ - grip;
			v3 = v3 * (qc::ArrayGet_vr_mpt_f(i), F(OFS_RETURN));
			l0 = grip + v3;
			// curvedOuter = curvedOuter + (VR_SegmentBox(c0, c0 + d, outer - half, outer + half) >= 0);
			t2 = qc::VR_SegmentBox(c0, c0 + d, outer - half, outer + half) >= 0.0f;
			curvedOuter = curvedOuter + t2;
			// curvedInner = curvedInner + (VR_SegmentBox(c0, c0 + d, inner - half, inner + half) >= 0);
			t2 = qc::VR_SegmentBox(c0, c0 + d, inner - half, inner + half) >= 0.0f;
			curvedInner = curvedInner + t2;
			// straightOuter = straightOuter + (VR_SegmentBox(l0, l0 + d, outer - half, outer + half) >= 0);
			t2 = qc::VR_SegmentBox(l0, l0 + d, outer - half, outer + half) >= 0.0f;
			straightOuter = straightOuter + t2;
			// straightInner = straightInner + (VR_SegmentBox(l0, l0 + d, inner - half, inner + half) >= 0);
			t2 = qc::VR_SegmentBox(l0, l0 + d, inner - half, inner + half) >= 0.0f;
			straightInner = straightInner + t2;
			// }
		}
		i = i + 1.0f;
	}
	// self = was;
	G->self = Ent (was);
	// float pass = (ok && (kind == VR_ADMELEE_FURY) && bend && (most > 3) && (curvedOuter > 0) && (curvedInner == 0) &&
	t2 = ((ok && (kind == G->TRUE_)) && bend) && (most > 3.0f);
	t2 = t2 && (curvedOuter > 0.0f);
	t2 = t2 && (curvedInner == 0.0f);
	// (straightOuter == 0) && (straightInner > 0));
	t2 = t2 && (straightOuter == 0.0f);
	pass = t2 && (straightInner > 0.0f);
	// bprint(sprintf("admelee curve: kind %g bent %g, %.2f units off the line at most\n", kind, bend, most));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70861, "admelee curve: kind %g bent %g, %.2f units off the line at m..."), kind, bend, most));
	// curvedOuter, straightOuter, curvedInner, straightInner, pass ? "PASS" : "FAIL"));
	if (pass != 0.0f)
	{
		ternary_77561 = QSTR(53506, "PASS");
	}
	else
	{
		ternary_77561 = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70862, "admelee curve: the bow's outside struck by the curved points..."), curvedOuter, straightOuter, curvedInner, straightInner, ternary_77561));
	// };
}

// vr_ad_melee.qc:897
void VR_ADMelee_HolsterTest (int p, float xNew)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_HolsterTest, 3);
	float pass, hs, k, ternary, kind, ternary_77506, ternary_77507, flags, refused, inHolster, handEmpty, want, good, t0, t2, t3, t5, t7;
	int was, lying, e, ternary_77517, ternary_77518, ternary_77519;
	// float pass = TRUE;
	pass = G->TRUE_;
	// float hs = QVR_HS_LEFT_HIP_HOLSTER;
	hs = G->AID_LAVA_NAILS_;
	// for(float k = 0; k < (xNew ? 4 : 3); k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (xNew != 0.0f)
		{
			ternary = 4.0f;
		}
		else
		{
			ternary = 3.0f;
		}
		if (!(k < ternary)) break;
		// float kind = (k == 0) ? VR_ADMELEE_HAMMER : ((k == 1) ? VR_ADMELEE_MACE : VR_ADMELEE_FURY);
		if (k == 0.0f)
		{
			ternary_77506 = G->AID_LAVA_NAILS_;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77507 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
			}
			else
			{
				ternary_77507 = G->TRUE_;
			}
			ternary_77506 = ternary_77507;
		}
		kind = ternary_77506;
		// if(xNew) // (`vr_ad_test 135`: the four monster swords)
		if (xNew != 0.0f)
		{
			// kind = VR_ADMELEE_PHANTOM + k;
			kind = G->AID_PLASMA_ + k;
		}
		// float flags = VR_ADMelee_Flags(kind);
		flags = qc::VR_ADMelee_Flags(kind);
		// VR_ADMelee_Ensure(kind);
		qc::VR_ADMelee_Ensure(kind);
		// VR_ADMelee_Hand(p, cVR_MainHand, flags);
		qc::VR_ADMelee_Hand(p, G->TRUE_, flags);
		// entity was = self;
		was = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// setHolsterWeapon(hs, WID_FIST);
		qc::setHolsterWeapon(hs, 0.0f);
		// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
		I(OFS_RETURN) = qc::WeaponIdToModel(0.0f, 0.0f);
		qc::setHolsterWeaponModel(hs, QI(F(OFS_RETURN)));
		// setHolsterWeaponFlags(hs, 0);
		qc::setHolsterWeaponFlags(hs, 0.0f);
		// VRSetEntHolsterWeaponInst(p, hs, world);
		qc::VRSetEntHolsterWeaponInst(p, hs, G->world.ofs ());
		// float refused = vr_holster_refused;
		refused = G->vr_holster_refused;
		// VRLetGoAtHolster(p, cVR_MainHand, hs, VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeaponFlags(p, cVR_MainHand), TRUE);
		t0 = E(p)->weapon;
		t3 = t0 + (E(p)->weapon2 * 0.0f);
		t2 = E(p)->weaponflags;
		t5 = E(p)->weaponflags2 * 0.0f;
		qc::VRLetGoAtHolster(p, G->TRUE_, hs, t3, t2 + t5, G->TRUE_);
		// float inHolster = ((getHolsterWeapon(hs) == WID_SWORD) && (VR_ADMelee_Kind(getHolsterWeaponFlags(hs)) == kind));
		t3 = qc::getHolsterWeapon(hs) == 13.0f;
		if (QI(t3))
		{
			t5 = qc::VR_ADMelee_Kind(qc::getHolsterWeaponFlags(hs)) == kind;
		}
		inHolster = t3 && t5;
		// float handEmpty = VRIsHandEmpty(p, cVR_MainHand);
		handEmpty = qc::VRIsHandEmpty(p, G->TRUE_);
		// entity lying = world;
		lying = G->world.ofs ();
		// for(entity e = findradius(p.origin, 96); e; e = e.chain)
		e = QBUILTINI(qb::findradius, E(p)->origin, 96.0f);
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if((e.classname == "thrown_weapon") && (e.weapon == WID_SWORD) && (VR_ADMelee_Kind(e.weaponflags) == kind))
			t3 = QCPP_SEQ(E(e)->classname, QSTR(53762, "thrown_weapon"));
			if (QI(t3))
			{
				t5 = E(e)->weapon == 13.0f;
			}
			t3 = t3 && t5;
			if (QI(t3))
			{
				t5 = qc::VR_ADMelee_Kind(E(e)->weaponflags) == kind;
			}
			if (t3 && t5)
			{
				// lying = e;
				lying = e;
			}
			// }
			e = E(e)->chain.ofs ();
		}
		// self = was;
		G->self = Ent (was);
		// float want = VR_ADMelee_Holsterable(kind);
		want = qc::VR_ADMelee_Holsterable(kind);
		// float good = want ? (inHolster && handEmpty) : (!inHolster && handEmpty && (lying != world) && (vr_holster_refused > refused));
		if (want != 0.0f)
		{
			ternary_77517 = QI(inHolster && handEmpty);
		}
		else
		{
			t3 = ((!inHolster) && handEmpty) && (lying != G->world.ofs ());
			ternary_77517 = QI(t3 && (G->vr_holster_refused > refused));
		}
		good = QF(ternary_77517);
		// VR_ADMelee_Name(kind), want, inHolster, handEmpty, lying != world, vr_holster_refused - refused,
		I(OFS_RETURN) = qc::VR_ADMelee_Name(kind);
		t3 = lying != G->world.ofs ();
		t5 = G->vr_holster_refused - refused;
		// good ? "ok" : "WRONG"));
		t7 = F(OFS_RETURN);
		if (good != 0.0f)
		{
			ternary_77518 = QSTR(61735, "ok");
		}
		else
		{
			ternary_77518 = QSTR(61736, "WRONG");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70863, "admelee holster: %s: holsterable %g, in the holster %g, hand..."), t7, want, inHolster, handEmpty, t3, t5, ternary_77518));
		// pass = (pass && good);
		pass = pass && good;
		// if(lying != world)
		if (lying != G->world.ofs ())
		{
			// remove(lying);
			QBUILTIN(qb::remove, lying);
		}
		// }
		k = k + 1.0f;
	}
	// bprint(sprintf("admelee holster: %s\n", pass ? "PASS" : "FAIL"));
	if (pass != 0.0f)
	{
		ternary_77519 = QSTR(53506, "PASS");
	}
	else
	{
		ternary_77519 = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70864, "admelee holster: %s\n"), ternary_77519));
	// };
}

// vr_ad_melee.qc:949
int VR_FlailHead_Nearest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Nearest, 5);
	float t2 = F(77504); // (read before written on a path: the VM's slot)
	float t0;
	int best, w;
	bool t1;
	// entity best = world;
	best = G->world.ofs ();
	// for(entity w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
	w = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!w) break;
		// if(VR_FlailHead_IsFlail(w) && (!best || vlen(w.origin - p.origin) < vlen(best.origin - p.origin)))
		t0 = qc::VR_FlailHead_IsFlail(w);
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = QCPP_ENOT(best);
			if (!t1)
			{
				t2 = qbi::vlen(E(w)->origin - E(p)->origin);
				t2 = t2 < qbi::vlen(E(best)->origin - E(p)->origin);
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// best = w;
			best = w;
		}
		// }
		w = QBUILTINI(qb::find, w, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// return best;
	return best;
}

// vr_ad_melee.qc:962
void VR_FlailHead_Test (float request, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlailHead_Test, 3);
	float handles, heads, paired, orphans, bare, ternary, dw, t0, t2, t4;
	int was, e, g_, n, m, ternary_77513, ternary_77514, h, ternary_77516, ternary_77517;
	// entity was = self;
	was = G->self.ofs ();
	// if(request == 165)
	if (request == 165.0f)
	{
		// float handles = 0, heads = 0, paired = 0, orphans = 0, bare = 0;
		handles = 0.0f;
		heads = 0.0f;
		paired = 0.0f;
		orphans = 0.0f;
		bare = 0.0f;
		// for(entity e = nextent(world); e; e = nextent(e))
		e = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(e.classname == "vr_flailhead")
			if (QCPP_SEQ(E(e)->classname, QSTR(70817, "vr_flailhead")))
			{
				// heads++;
				heads = heads + 1.0f;
				// entity g = VR_FlailHead_Handle(e);
				g_ = qc::VR_FlailHead_Handle(e);
				// if(g)
				if (g_)
				{
					// paired++;
					paired = paired + 1.0f;
					// e.origin, vlen(e.origin - g.origin), vlen(e.velocity)));
					t0 = qbi::vlen(E(e)->origin - E(g_)->origin);
					F(OFS_RETURN) = qbi::vlen(E(e)->velocity);
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70865, "flailhead: handle at %v, head at %v, %.1f units apart, head ..."), E(g_)->origin, E(e)->origin, t0, F(OFS_RETURN)));
					// else
					// orphans++;
				}
				else
				{
					orphans = orphans + 1.0f;
					// else if(VR_FlailHead_IsFlail(e))
				}
			}
			else
			{
				t0 = qc::VR_FlailHead_IsFlail(e) != 0.0f;
				if (QI(t0))
				{
					// handles++;
					handles = handles + 1.0f;
					// bare += VR_FlailHead_Of(e) ? 0 : 1;
					t0 = QF(qc::VR_FlailHead_Of(e));
					if (QI(t0))
					{
						ternary = 0.0f;
					}
					else
					{
						ternary = 1.0f;
					}
					bare = bare + ternary;
				}
				// }
			}
			e = QBUILTINI(qb::nextent, e);
		}
		// handles, heads, paired, orphans, bare));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70866, "flailhead: %g handles lying about, %g heads, %g paired, %g o..."), handles, heads, paired, orphans, bare));
		// vr_flailhead_made, vr_flailhead_handed, vr_flailhead_taken, p.weapon, VR_ADMelee_Kind(p.weaponflags)));
		F(OFS_RETURN) = qc::VR_ADMelee_Kind(E(p)->weaponflags);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70867, "flailhead: %g made (%g from a hand), %g handed to a hand; ma..."), G->vr_flailhead_made, G->vr_flailhead_handed, G->vr_flailhead_taken, E(p)->weapon, F(OFS_RETURN)));
		// return;
		return;
	}
	// if(request == 166)
	if (request == 166.0f)
	{
		// float dw = VRGetEntWeapon(p, cVR_MainHand);
		t0 = E(p)->weapon;
		dw = t0 + (E(p)->weapon2 * 0.0f);
		// self = p;
		G->self = Ent (p);
		// DropWeaponInHand(p, cVR_MainHand, dw, VRGetEntWeaponFlags(p, cVR_MainHand));
		t2 = E(p)->weaponflags;
		qc::DropWeaponInHand(p, G->TRUE_, dw, t2 + (E(p)->weaponflags2 * 0.0f));
		// self = was;
		G->self = Ent (was);
		// bprint(sprintf("flailhead: dropped %s from the main hand (its head was at %v)\n", WeaponIdToWeaponName(dw), p.vr_flail_head));
		I(OFS_RETURN) = qc::WeaponIdToWeaponName(dw);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70868, "flailhead: dropped %s from the main hand (its head was at %v..."), F(OFS_RETURN), E(p)->vr_flail_head));
		// return;
		return;
	}
	// entity n = VR_FlailHead_Nearest(p);
	n = qc::VR_FlailHead_Nearest(p);
	// if(request == 169)
	if (request == 169.0f)
	{
		// entity m = VR_ADWeapons_Make(p, 346, 64);
		m = qc::VR_ADWeapons_Make(p, 346.0f, 64.0f);
		// bprint(sprintf("flailhead: made %s, its head %s\n", m ? m.netname : "nothing", VR_FlailHead_Of(m) ? "there" : "none"));
		if (m)
		{
			ternary_77513 = E(m)->netname.id ();
		}
		else
		{
			ternary_77513 = QSTR(54842, "nothing");
		}
		t4 = QF(qc::VR_FlailHead_Of(m));
		if (QI(t4))
		{
			ternary_77514 = QSTR(61806, "there");
		}
		else
		{
			ternary_77514 = QSTR(53498, "none");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70869, "flailhead: made %s, its head %s\n"), ternary_77513, ternary_77514));
		// return;
		return;
	}
	// if(!n)
	if (!n)
	{
		// bprint("flailhead: no flail lying about\n");
		QBUILTIN(qb::bprint, QSTR(70870, "flailhead: no flail lying about\n"));
		// return;
		return;
	}
	// entity h = VR_FlailHead_Of(n);
	h = qc::VR_FlailHead_Of(n);
	// if(request == 167)
	if (request == 167.0f)
	{
		// bprint(sprintf("flailhead: the flail at %v (its head %s at %v) taken\n", n.origin, h ? "there" : "none", h.origin));
		if (h)
		{
			ternary_77516 = QSTR(61806, "there");
		}
		else
		{
			ternary_77516 = QSTR(53498, "none");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70871, "flailhead: the flail at %v (its head %s at %v) taken\n"), E(n)->origin, ternary_77516, E(h)->origin));
		// VR_ADMelee_Take(p, n, cVR_MainHand);
		qc::VR_ADMelee_Take(p, n, G->TRUE_);
		// return;
		return;
	}
	// if(request == 168)
	if (request == 168.0f)
	{
		// makevectors(p.angles_y * '0 1 0');
		QBUILTIN(qb::makevectors, E(p)->angles.y * glm::vec3(0.0f, 1.0f, 0.0f));
		// n.velocity = v_right * 700 + '0 0 250';
		Ent (n).set (&qfields::velocity, (G->v_right * 700.0f) + glm::vec3(0.0f, 0.0f, 250.0f));
		// bprint(sprintf("flailhead: the flail kicked from %v\n", n.origin));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70872, "flailhead: the flail kicked from %v\n"), E(n)->origin));
		// return;
		return;
	}
	// if(request == 170)
	if (request == 170.0f)
	{
		// if(h)
		if (h)
		{
			// VRSetHandEmpty(p, cVR_MainHand);
			qc::VRSetHandEmpty(p, G->TRUE_);
			// VR_Carry_Start(p, cVR_MainHand, h);
			qc::VR_Carry_Start(p, G->TRUE_, h);
		}
		// bprint(sprintf("flailhead: head %s, carried by %s\n", h ? "there" : "none", h.carry_player.classname));
		if (h)
		{
			ternary_77517 = QSTR(61806, "there");
		}
		else
		{
			ternary_77517 = QSTR(53498, "none");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70873, "flailhead: head %s, carried by %s\n"), ternary_77517, E(E(h)->carry_player)->classname.bits ()));
		// return;
		return;
	}
	// };
}

// vr_ad_melee.qc:1044
void AD_MeleeTest (float request, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MeleeTest, 2);
	float m1, ternary, ternary_77503, ternary_77504, m2, ternary_77506, ternary_77507, ternary_77508, lone, ternary_77510, ternary_77511, ternary_77512, heavy, ternary_77514, a, ternary_77516, ternary_77517, ternary_77518, b, ternary_77520, ternary_77521, ternary_77522, ternary_77524, ternary_77525, kind, ternary_77527, t0;
	int t;
	// if(!cvar_hget(cvarh_vr_ad_mounted))
	t0 = qbi::cvar_hget(G->cvarh_vr_ad_mounted);
	if (!QI(t0))
	{
		// bprint("admelee: Arcane Dimensions' data is not loaded\n");
		QBUILTIN(qb::bprint, QSTR(70874, "admelee: Arcane Dimensions' data is not loaded\n"));
		// return;
		return;
	}
	// if(request >= 165 && request <= 170) { VR_FlailHead_Test(request, p); return; }
	if ((request >= 165.0f) && (request <= 170.0f))
	{
		qc::VR_FlailHead_Test(request, p);
		return;
	}
	// if(request == 123 || request == 125) { VR_ADMelee_TakeNearest(p, request == 125); return; }
	if ((request == 123.0f) || (request == 125.0f))
	{
		qc::VR_ADMelee_TakeNearest(p, float(request == 125.0f));
		return;
	}
	// if(request == 124) { VR_ADMelee_ReportCarried(p); return; }
	if (request == 124.0f)
	{
		qc::VR_ADMelee_ReportCarried(p);
		return;
	}
	// if(request == 126) { VR_ADMelee_CurveTest(p); return; }
	if (request == 126.0f)
	{
		qc::VR_ADMelee_CurveTest(p);
		return;
	}
	// if(request == 127 || request == 135) { VR_ADMelee_HolsterTest(p, request == 135); return; }
	if ((request == 127.0f) || (request == 135.0f))
	{
		qc::VR_ADMelee_HolsterTest(p, float(request == 135.0f));
		return;
	}
	// if(request >= 136 && request <= 139)
	if ((request >= 136.0f) && (request <= 139.0f))
	{
		// float m1 = request == 136 ? VR_ADMELEE_PHANTOM : (request == 137 ? VR_ADMELEE_DPRINCE :
		if (request == 136.0f)
		{
			ternary = G->AID_PLASMA_;
		}
		else
		{
			if (request == 137.0f)
			{
				ternary_77503 = G->FL_CLIENT_;
				// (request == 138 ? VR_ADMELEE_JUSTICE : VR_ADMELEE_JUDGE));
			}
			else
			{
				if (request == 138.0f)
				{
					ternary_77504 = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
				}
				else
				{
					ternary_77504 = G->MOVETYPE_BOUNCE_;
				}
				ternary_77503 = ternary_77504;
			}
			ternary = ternary_77503;
		}
		m1 = ternary;
		// float m2 = request == 136 ? VR_ADMELEE_JUSTICE : (request == 137 ? VR_ADMELEE_JUDGE :
		if (request == 136.0f)
		{
			ternary_77506 = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
		}
		else
		{
			if (request == 137.0f)
			{
				ternary_77507 = G->MOVETYPE_BOUNCE_;
				// (request == 138 ? VR_ADMELEE_PHANTOM : VR_ADMELEE_DPRINCE));
			}
			else
			{
				if (request == 138.0f)
				{
					ternary_77508 = G->AID_PLASMA_;
				}
				else
				{
					ternary_77508 = G->FL_CLIENT_;
				}
				ternary_77507 = ternary_77508;
			}
			ternary_77506 = ternary_77507;
		}
		m2 = ternary_77506;
		// VR_ADMelee_Ensure(m1);
		qc::VR_ADMelee_Ensure(m1);
		// VR_ADMelee_Ensure(m2);
		qc::VR_ADMelee_Ensure(m2);
		// VR_ADMelee_Hand(p, cVR_MainHand, VR_ADMelee_Flags(m1));
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(m1);
		qc::VR_ADMelee_Hand(p, G->TRUE_, F(OFS_RETURN));
		// VR_ADMelee_Hand(p, cVR_OffHand, VR_ADMelee_Flags(m2));
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(m2);
		qc::VR_ADMelee_Hand(p, G->cVR_OffHand, F(OFS_RETURN));
		// VR_ADMelee_Hold(p, cVR_MainHand);
		qc::VR_ADMelee_Hold(p, G->TRUE_);
		// VR_ADMelee_Hold(p, cVR_OffHand);
		qc::VR_ADMelee_Hold(p, G->cVR_OffHand);
		// return;
		return;
	}
	// if(request == 147)
	if (request == 147.0f)
	{
		// VR_ADMelee_Hold(p, cVR_MainHand); // (the hold as drawn now: the tip from the hand)
		qc::VR_ADMelee_Hold(p, G->TRUE_);
		// return;
		return;
	}
	// if(request == 146)
	if (request == 146.0f)
	{
		// VR_ADMelee_Ensure(VR_ADMELEE_FLAIL);
		qc::VR_ADMelee_Ensure(G->IID_WETSUIT_);
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// VR_ADMelee_Hand(p, cVR_MainHand, VR_ADMelee_Flags(VR_ADMELEE_FLAIL));
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_WETSUIT_);
		qc::VR_ADMelee_Hand(p, G->TRUE_, F(OFS_RETURN));
		// VR_ADMelee_Hold(p, cVR_MainHand);
		qc::VR_ADMelee_Hold(p, G->TRUE_);
		// return;
		return;
	}
	// if(request >= 171 && request <= 174)
	if ((request >= 171.0f) && (request <= 174.0f))
	{
		// float lone = request == 171 ? VR_ADMELEE_FURY : (request == 172 ? VR_ADMELEE_JUDGE :
		if (request == 171.0f)
		{
			ternary_77510 = G->TRUE_;
		}
		else
		{
			if (request == 172.0f)
			{
				ternary_77511 = G->MOVETYPE_BOUNCE_;
				// (request == 173 ? VR_ADMELEE_HAMMER : VR_ADMELEE_MACE));
			}
			else
			{
				if (request == 173.0f)
				{
					ternary_77512 = G->AID_LAVA_NAILS_;
				}
				else
				{
					ternary_77512 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
				}
				ternary_77511 = ternary_77512;
			}
			ternary_77510 = ternary_77511;
		}
		lone = ternary_77510;
		// VR_ADMelee_Ensure(lone);
		qc::VR_ADMelee_Ensure(lone);
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// VR_ADMelee_Hand(p, cVR_MainHand, VR_ADMelee_Flags(lone));
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(lone);
		qc::VR_ADMelee_Hand(p, G->TRUE_, F(OFS_RETURN));
		// VR_ADMelee_Hold(p, cVR_MainHand);
		qc::VR_ADMelee_Hold(p, G->TRUE_);
		// return;
		return;
	}
	// if(request == 128 || request == 129)
	if ((request == 128.0f) || (request == 129.0f))
	{
		// float heavy = request == 128 ? VR_ADMELEE_HAMMER : VR_ADMELEE_MACE;
		if (request == 128.0f)
		{
			ternary_77514 = G->AID_LAVA_NAILS_;
		}
		else
		{
			ternary_77514 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		}
		heavy = ternary_77514;
		// VR_ADMelee_Ensure(heavy);
		qc::VR_ADMelee_Ensure(heavy);
		// VR_ADMelee_Hand(p, cVR_MainHand, VR_ADMelee_Flags(heavy));
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(heavy);
		qc::VR_ADMelee_Hand(p, G->TRUE_, F(OFS_RETURN));
		// VR_ADMelee_Hold(p, cVR_MainHand);
		qc::VR_ADMelee_Hold(p, G->TRUE_);
		// return;
		return;
	}
	// if(request >= 116 && request <= 119)
	if ((request >= 116.0f) && (request <= 119.0f))
	{
		// float a = request == 116 ? VR_ADMELEE_FURY : (request == 117 ? VR_ADMELEE_DKNIGHT : (request == 118 ?
		if (request == 116.0f)
		{
			ternary_77516 = G->TRUE_;
		}
		else
		{
			if (request == 117.0f)
			{
				ternary_77517 = G->VR_ATT_DAGGER_;
			}
			else
			{
				if (request == 118.0f)
				{
					// VR_ADMELEE_DGUARD : VR_ADMELEE_MACE));
					ternary_77518 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
				}
				else
				{
					ternary_77518 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
				}
				ternary_77517 = ternary_77518;
			}
			ternary_77516 = ternary_77517;
		}
		a = ternary_77516;
		// float b = request == 116 ? VR_ADMELEE_FURY : (request == 117 ? VR_ADMELEE_ZKNIGHT : (request == 118 ?
		if (request == 116.0f)
		{
			ternary_77520 = G->TRUE_;
		}
		else
		{
			if (request == 117.0f)
			{
				ternary_77521 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			else
			{
				if (request == 118.0f)
				{
					// VR_ADMELEE_HAMMER : 0));
					ternary_77522 = G->AID_LAVA_NAILS_;
				}
				else
				{
					ternary_77522 = 0.0f;
				}
				ternary_77521 = ternary_77522;
			}
			ternary_77520 = ternary_77521;
		}
		b = ternary_77520;
		// VR_ADMelee_Ensure(a);
		qc::VR_ADMelee_Ensure(a);
		// VR_ADMelee_Ensure(b);
		qc::VR_ADMelee_Ensure(b);
		// VR_ADMelee_Hand(p, cVR_MainHand, VR_ADMelee_Flags(a));
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(a);
		qc::VR_ADMelee_Hand(p, G->TRUE_, F(OFS_RETURN));
		// if(b)
		if (b != 0.0f)
		{
			// VR_ADMelee_Hand(p, cVR_OffHand, VR_ADMelee_Flags(b));
			F(OFS_RETURN) = qc::VR_ADMelee_Flags(b);
			qc::VR_ADMelee_Hand(p, G->cVR_OffHand, F(OFS_RETURN));
			// else
			// VR_ADMelee_Hand(p, cVR_OffHand, 0); // (the knight's own sword beside it, to compare)
		}
		else
		{
			qc::VR_ADMelee_Hand(p, G->cVR_OffHand, 0.0f);
			// VR_ADMelee_Hold(p, cVR_MainHand);
		}
		qc::VR_ADMelee_Hold(p, G->TRUE_);
		// if(b)
		if (b != 0.0f)
		{
			// VR_ADMelee_Hold(p, cVR_OffHand);
			qc::VR_ADMelee_Hold(p, G->cVR_OffHand);
		}
		// return;
		return;
	}
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "vr_admelee_test";
	Ent (t).set (&qfields::classname, game::Str (QSTR(70875, "vr_admelee_test")));
	// t.owner = p;
	Ent (t).set (&qfields::owner, Ent (p));
	// if(request >= 120 && request <= 122)
	if ((request >= 120.0f) && (request <= 122.0f))
	{
		// vr_admelee_class = request == 120 ? ad_CT_MONHELLK : (request == 121 ? ad_CT_MONDLORD : ad_CT_MONDGUARDQ);
		if (request == 120.0f)
		{
			ternary_77524 = G->VR_ESHOVE_DECEL_;
		}
		else
		{
			if (request == 121.0f)
			{
				ternary_77525 = G->ad_CT_MONDLORD;
			}
			else
			{
				ternary_77525 = G->ad_CT_MONDGUARDQ;
			}
			ternary_77524 = ternary_77525;
		}
		G->vr_admelee_class = ternary_77524;
		// vr_admelee_flags = QVR_WPNFLAG_USE_SECONDARY_AMMO; // (Quake VR's hell knight's sword)
		G->vr_admelee_flags = G->TRUE_;
		// else if(request == 145)
	}
	else if (request == 145.0f)
	{
		// vr_admelee_class = ad_CT_MONDSERG; // (the death sergeant's flail)
		G->vr_admelee_class = G->ad_CT_MONDSERG;
		// vr_admelee_flags = VR_ADMelee_Flags(VR_ADMELEE_FLAIL);
		G->vr_admelee_flags = qc::VR_ADMelee_Flags(G->IID_WETSUIT_);
		// else
		// float kind = request >= 131 ? request - 124 : request - 109; // (131-134: the four monster swords, kinds 7-10)
	}
	else
	{
		if (request >= 131.0f)
		{
			ternary_77527 = request - 124.0f;
		}
		else
		{
			ternary_77527 = request - 109.0f;
		}
		kind = ternary_77527;
		// vr_admelee_class = VR_ADMelee_ClassOf(kind);
		G->vr_admelee_class = qc::VR_ADMelee_ClassOf(kind);
		// vr_admelee_flags = VR_ADMelee_Flags(kind);
		G->vr_admelee_flags = qc::VR_ADMelee_Flags(kind);
		// vr_admelee_step = 0;
	}
	G->vr_admelee_step = 0.0f;
	// vr_admelee_ok = TRUE;
	G->vr_admelee_ok = G->TRUE_;
	// vr_admelee_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
	G->vr_admelee_grip = qbi::cvar_hget(G->cvarh_vr_weapon_grip_mode);
	// cvar_set("vr_weapon_grip_mode", "1"); // (the weapons stay in hands not gripping; as it was again at the end)
	QBUILTIN(qb::cvar_set, QSTR(53387, "vr_weapon_grip_mode"), QSTR(54853, "1"));
	// t.think = VR_ADMelee_Think;
	Ent (t).set (&qfields::think, G->VR_ADMelee_Think);
	// t.nextthink = time + 0.1;
	Ent (t).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ADMelee_ForClass ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADMelee_ForClass (F(OFS_PARM0));
}
void VR_ADMelee_Ensure ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_Ensure (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ADMelee_Prepare ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_Prepare (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ADMelee_Placed ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_Placed (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ADMelee_EnsureCarried ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_EnsureCarried (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ADMelee_DropOne ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_DropOne (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ADMelee_KnightSwordOf ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADMelee_KnightSwordOf (F(OFS_PARM0));
}
void VR_ADMelee_PhantomDrop ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADMelee_PhantomDrop ();
}
void VR_ADMelee_Drop ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_Drop ();
	QCPP_DONEG();
}
void VR_Flail_Rattle ()
{
	float *const qg = qcvm->globals;
	qc::VR_Flail_Rattle (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Flail_Hit ()
{
	float *const qg = qcvm->globals;
	qc::VR_Flail_Hit (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), QV(OFS_PARM3), QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
	QCPP_DONEG();
}
void VR_FlailHead_IsFlail ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FlailHead_IsFlail (I(OFS_PARM0));
}
void VR_FlailHead_Of ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_FlailHead_Of (I(OFS_PARM0));
}
void VR_FlailHead_Handle ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_FlailHead_Handle (I(OFS_PARM0));
}
void VR_FlailHead_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlailHead_Think ();
	QCPP_DONEG();
}
void VR_FlailHead_Impact ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlailHead_Impact (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlailHead_Attach ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlailHead_Attach (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlailHead_Taken ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlailHead_Taken (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_FlailHead_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlailHead_Frame ();
	QCPP_DONEG();
}
void VR_ADMelee_Report ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_Report (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ADMelee_Take ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_Take (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_ADMelee_Hand ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_Hand (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_ADMelee_Blow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADMelee_Blow (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_ADMelee_Hold ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_Hold (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ADMelee_ClassOf ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADMelee_ClassOf (F(OFS_PARM0));
}
void VR_ADMelee_Finish ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_Finish ();
	QCPP_DONEG();
}
void VR_ADMelee_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_Think ();
	QCPP_DONEG();
}
void VR_ADMelee_Carried ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADMelee_Carried (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
}
void VR_ADMelee_TakeNearest ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_TakeNearest (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ADMelee_ReportCarried ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_ReportCarried (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ADMelee_CurveTest ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_CurveTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ADMelee_HolsterTest ()
{
	float *const qg = qcvm->globals;
	qc::VR_ADMelee_HolsterTest (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FlailHead_Nearest ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_FlailHead_Nearest (I(OFS_PARM0));
}
void VR_FlailHead_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlailHead_Test (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void AD_MeleeTest ()
{
	float *const qg = qcvm->globals;
	qc::AD_MeleeTest (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
